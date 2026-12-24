import serial
import pymysql
import time
import os
import json

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
SETTINGS_PATH = os.path.join(BASE_DIR, "settings.json")

day_threshold = 1000
night_threshold = 300

def update_threshold_value():
	global day_threshold, night_threshold

	if not os.path.exists(SETTINGS_PATH):
		print("No JSON found")
		return
	with open(SETTINGS_PATH, "r") as f:
		data = json.load(f)
		if day_threshold == data["day"] and night_threshold == data["night"]:
			return
		
		day_threshold = data["day"]
		night_threshold = data["night"]

def save_to_database(db, cursor, light, air, ground):
	try:
		query = "INSERT INTO sensor_data (light_level, air_motion, ground_motion) VALUES (%s, %s, %s)"
		values = (light, air, ground)
		cursor.execute(query, values)
		db.commit()
		
		print(f"Data saved: {values}")
	except Exception as e:
		print(f"Error : {e}")
		
def send_command(arduino, light, air, ground):
	try:
		# Day - Birds
		if (light > day_threshold):
			if air == 1:
				arduino.write(b'A')
				print("Command Sent: A - Bird Detected!")
				
		# Night - Rodents
		elif (light < night_threshold):
			if ground == 1:
				arduino.write(b'G')
				print("Command Sent: G - Rodent Detected!")
		
	except Exception as e:
		print(f"Error : {e}")



ARDUINO_PORT = "/dev/ttyUSB0"

DB_HOST = "localhost"
DB_USER = "shuen"
DB_PASSWORD = ""
DB_NAME = "pest_sensor"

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
	
	# Connect Arduino
	arduino = serial.Serial(ARDUINO_PORT, 9600)
	time.sleep(2)
	print("Arduino Connected Successfully")
	
	while True:
		# Insert data into Database
		if arduino.in_waiting > 0:
			raw_data = arduino.readline().decode("utf-8").strip()
			data_list = raw_data.split(",")
			update_threshold_value()
			
			if len(data_list) == 3:
				light, air, ground = tuple(int(x) for x in data_list)
				save_to_database(db, cursor, light, air, ground)
				send_command(arduino, light, air, ground)
	
except Exception as e:
	print(f"Error: {e}")