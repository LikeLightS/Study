from flask import Flask, render_template, request, jsonify
import pymysql
import json
import os
from datetime import datetime, timedelta
import logging

app = Flask(__name__)

# == Database config ==
db_host = "localhost"
db_user = "shuen"
db_password = ""
db_name = "pest_sensor"

def db_connect():
    return pymysql.connect(
		host=db_host,
		user=db_user,
		password=db_password,
		database=db_name,
        cursorclass=pymysql.cursors.DictCursor
	)


BASE_DIR = os.path.dirname(os.path.abspath(__file__))
SETTINGS_PATH = os.path.join(BASE_DIR, "settings.json")


# == Helper Functions ==
def load_settings():
    if not os.path.exists(SETTINGS_PATH):
        print("No JSON found")
        return {"day": 1000, "night":300} # Default
    with open(SETTINGS_PATH, "r") as f:
        return json.load(f)


def today_total_trigger(name, today):
    query = f"SELECT COUNT(*) as count FROM sensor_data WHERE {name} = 1 AND DATE(timestamp) = %s"
    result = execute_query(query, (today,), fetch_all = False)
    return result["count"] if result else 0


def save_settings(data):
    with open(SETTINGS_PATH, "w") as f:
        json.dump(data, f, indent=4)


def execute_query(query, params = None, fetch_all = True):
    db = db_connect()
    cursor = db.cursor()

    try:
        cursor.execute(query, params or ())
        result = cursor.fetchall() if fetch_all else cursor.fetchone()
        return result
    except Exception as e:
        print(f"Database Error: {e}")
        return None
    finally:
        cursor.close()
        db.close()


# == Variables ==
sensitivity = load_settings()


# == Routes ==
@app.route("/")
def index():
    return render_template("index.html")


# == Metrics (light level, total air and ground) ==
@app.route("/api/metrics")
def metrics():
    today = datetime.now().strftime("%Y-%m-%d")

    # Light level
    query = "SELECT light_level FROM sensor_data ORDER BY timestamp DESC LIMIT 1"
    latest = execute_query(query, fetch_all=False)
    light_level = latest["light_level"] if latest else 0

    # Count number of trigger today
    air_count = today_total_trigger("air_motion", today)
    ground_count = today_total_trigger("ground_motion", today)

    # Convert to json
    return jsonify({
        "light_level": light_level,
        "air": air_count,
        "ground": ground_count
    })


# == Sensitivity adjustment ==
@app.route("/api/sensitivity", methods=["GET"])
def get_sensitivity():
    return jsonify(sensitivity)

# Update sensitivity
@app.route("/api/sensitivity", methods=["POST"])
def set_sensitivity():
    data = request.get_json()

    if "day" in data:
        sensitivity["day"] = int(data["day"])
    if "night" in data:
        sensitivity["night"] = int(data["night"])
    
    # Save to json
    save_settings(sensitivity)

    return jsonify({
        "status":"Sensitivity Updated",
        "value":sensitivity
    })


# == Line Graph ==
@app.route("/api/linegraph")
def line_graph():
    target = request.args.get("day", "today")

    if target == "yesterday":
        selected_date = (datetime.now() - timedelta(days=1)).strftime("%Y-%m-%d")
    else:
        selected_date = datetime.now().strftime("%Y-%m-%d")

    # Get total number of trigger for 24 hour
    query = """
        SELECT
        HOUR (timestamp) AS hour,
        SUM(CASE WHEN air_motion = 1 THEN 1 ELSE 0 END) AS air_total,
        SUM(CASE WHEN ground_motion = 1 THEN 1 ELSE 0 END) AS ground_total
        FROM sensor_data
        WHERE DATE(timestamp) = %s
        GROUP BY HOUR(timestamp)
        ORDER BY hour ASC
    """
    rows = execute_query(query, (selected_date,))
    if not rows: rows = []

    hours = [f"{h:02d}:00" for h in range(24)]
    air_data = [0] * 24
    ground_data = [0] * 24
    for row in rows:
        h = int(row["hour"])
        air_data[h] = row["air_total"]
        ground_data[h] = row["ground_total"]
    
    return jsonify({
        "date": selected_date,
        "label": hours,
        "air": air_data,
        "ground": ground_data
    })


# == Table ==
@app.route("/api/logs")
def logs():
    # Get sensor data rows
    query = """
        SELECT id, light_level, air_motion, ground_motion, timestamp
        FROM sensor_data
        ORDER BY timestamp DESC
        LIMIT 50
        """
    rows = execute_query(query)

    # Convert datetime to string
    for row in rows:
        row["timestamp"] = str(row["timestamp"])

    return jsonify(rows)




if __name__ == "__main__":
    app.run(host="0.0.0.0", port = 5000, debug = True)
