import serial
import pymysql
import time
import os
import json
import sys
import paho.mqtt.client as mqtt
import json
import requests


# = Settings Configuration =
BASE_DIR = os.path.dirname(os.path.abspath(__file__))
SETTINGS_PATH = os.path.join(BASE_DIR, "settings.json")

light_threshold = 500 # Default 500


# = Arduino =
ARDUINO_PORT = "/dev/ttyUSB0"
USE_MOCKDUINO = False # Use mocked Arduino for testing only

# = Database =
DB_HOST = "localhost"
DB_USER = "shuen"
DB_PASSWORD = ""
DB_NAME = "greenhouse_security"

# = Thingsboard =
THINGSBOARD_HOST = "10.244.45.182"
ACCESS_TOKEN = "YeyHzeEUeD2CklxczQVj"
PORT = 1883
mqtt_client = None

# = Discord =
DISCORD_WEBHOOK_URL = "https://discord.com/api/webhooks/1519954514243752026/dJHsZISAb1tafa09FZGoxsRV0nUrvhiNaXfmCuh3H7iaNSdHl_eIXVwXeyYsRgtHvtlD"


# = State Tracking Settings for PIR =
MAX_TOLERANCE_SECONDS = 3 # Acceptable seconds of ZERO before intruder left
MIN_INTRUDER_SECONDS = 3 # Seconds before counting as intruder

missing_motion_counter = 0 # Counts consecutive seconds of ZERO
detected_motion_counter = 0 # Counts consecutive seconds of ONE
intruder_detected = False


# ==============================
# ===== Threshold Function =====
# ==============================
def update_threshold_value():
	global light_threshold

	if not os.path.exists(SETTINGS_PATH):
		print("No JSON found")
		return
	with open(SETTINGS_PATH, "r") as f:
		settings = json.load(f)
		if "light_threshold" in settings:
			light_threshold = settings["light_threshold"]
		else:
			print("No light_threshold found.")


def on_threshold_received(data) -> None:
	global light_threshold

	light_threshold = data["light_threshold"]

	try:
		with open("settings.json", "w") as file:
			json.dump({"light_threshold": light_threshold}, file)
		print(f"💾 Settings saved locally: {light_threshold}")
	except Exception as e:
		print(f"Failed to save settings: {e}")


def on_message(client, userdata, msg):
	try:
		# Decode the JSON from Thingsboards
		payload = json.loads(msg.payload.decode("utf-8"))
		
		# Check for light_threshold
		if "light_threshold" in payload:
			on_threshold_received(payload)
			print(f"[CLOUD] Light threshold updated to: {light_threshold}")
			send_discord_alert(
				title="💡 LIGHT THRESHOLD UPDATED 💡",
				description=f"**Light Threshold** Threshold set to {light_threshold}.",
				color=16777002 # Yellow
			)
			
	except Exception as e:
		print(f"Failed to parse incoming cloud data: {e}")


# ============================================
# ===== Sending / Commucation Functions ======
# ============================================
def save_to_database(db, cursor, light: int, movement: int, intruder: int) -> None:
	try:
		db.ping(reconnect=True)

		query = "INSERT INTO sensor_data (light, movement, intruder) VALUES (%s, %s, %s)"
		values = (light, movement, intruder)
		cursor.execute(query, values)
		db.commit()
		
		print(f"Data saved: Light={light}, Movement={movement}, Intruder={intruder}")
	except Exception as e:
		print(f"Save to Database Error : {e}")


def send_command(arduino, light: int, movement: int, intruder: int) -> None:
	try:
		if light <= light_threshold and intruder:
			command = "ALARM_ON\n"
		else:
			command = "ALARM_OFF\n"

		arduino.write(command.encode("utf-8"))
		print(f"Command '{command.strip()}' sent to Arduino.")
	
	except Exception as e:
		print(f"Serial Write Error : {e}")


def send_to_thingsboard(light: int, movement: int, intruder_detected: int) -> None:
	payload = {
		"light": light,
		"movement": movement,
		"intruder": intruder_detected
	}

	mqtt_client.publish("v1/devices/me/telemetry", json.dumps(payload))
	print("Data sent to Thingsboard.")


def send_discord_alert(title: str, description: str, color: int) -> None:
	payload = {
		"embeds": [
			{
				"title": title,
				"description": description,
				"color": color
			}
		]
	}

	try:
		response = requests.post(DISCORD_WEBHOOK_URL, json=payload, timeout=5)
		response.raise_for_status() 
		print(f"Discord embed sent: {title}")
	except Exception as e:
		print(f"Discord Webhook Error: {e}")


# =================================
# ===== Edge / Main Functions =====
# =================================
def process_sensor_data(db, cursor, arduino, light: int, movement: int) -> None:
	global missing_motion_counter, detected_motion_counter, intruder_detected

	if movement == 1:
		missing_motion_counter = 0
		detected_motion_counter += 1

		if detected_motion_counter >= MIN_INTRUDER_SECONDS:
			if not intruder_detected and light <= light_threshold:
				print(f"An Intruder Detected.")
				send_discord_alert(
					title="🚨 SECURITY ALERT 🚨",
					description="**Motion detected!** An intruder has entered the greenhouse.",
					color=16711680 # Red
				)
				intruder_detected = True

	
	elif movement == 0:
		detected_motion_counter = 0

		if intruder_detected:
			missing_motion_counter += 1
			
			if missing_motion_counter >= MAX_TOLERANCE_SECONDS:
				intruder_detected = False
				print("Intruder has left the scene.")
				send_discord_alert(
					title="✅ AREA ALL CLEAR ✅",
					description="The intruder has **left** the scene.",
					color=65280 # Green
				)
				missing_motion_counter = 0
		else:
			missing_motion_counter = 0

	save_to_database(db, cursor, light, movement, int(intruder_detected))
	send_command(arduino, light, movement, int(intruder_detected))
	send_to_thingsboard(light, movement, int(intruder_detected))


def main():
	db = None
	cursor = None
	arduino = None
	update_threshold_value()

	try:
		# Connect Database
		db = pymysql.connect(
			host=DB_HOST,
			user=DB_USER,
			password=DB_PASSWORD,
			database=DB_NAME
		)
		cursor = db.cursor()
		print("Database Connected Successfully")

		# Connect Thingsboard
		global mqtt_client # Ensure it matches your global setup from before
		mqtt_client = mqtt.Client()
		mqtt_client.username_pw_set(ACCESS_TOKEN)
		mqtt_client.on_message = on_message
		mqtt_client.connect(THINGSBOARD_HOST, PORT, 60)
		mqtt_client.subscribe("v1/devices/me/attributes")
		mqtt_client.loop_start()
		print("ThingsBoard Connected Successfully")

		# Connect Arduino
		if USE_MOCKDUINO:
			import mockduino
			arduino = mockduino.MockArduino()
		else:
			arduino = serial.Serial(ARDUINO_PORT, 9600)
		time.sleep(2)
		print("Arduino Connected Successfully")
			
		while True: # Collect data from Arduino
			if arduino.in_waiting > 0:
				try:
					line = arduino.readline().decode("utf-8").strip()
					data_list = line.split(",")
					
					# Expected value = [LDR, PIR]
					if len(data_list) == 2:
						light = int(data_list[0])
						movement = int(data_list[1])

						process_sensor_data(db, cursor, arduino, light, movement)
				
				except ValueError:
					print(f"Could not parse data: {line}")
				except Exception as e:
					print(f"Processing Error : {e}")

			time.sleep(0.1)

	except KeyboardInterrupt:
		print("Program Stopped. Keyboard Interrupted.")

	except Exception as e:
		print(f"Error: {e}")

	finally:
		print("Cleaning up system...")
		
		if mqtt_client:
			mqtt_client.loop_stop()
			mqtt_client.disconnect()
		if cursor:
			cursor.close()
		if db:
			db.close()
		if arduino and arduino.is_open:
			arduino.close()
		
		print("Shutting Down.")
		sys.exit(0)

if __name__ == "__main__":
	main()