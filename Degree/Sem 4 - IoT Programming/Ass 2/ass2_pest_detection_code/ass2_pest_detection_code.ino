# include <Servo.h>

// == Components ==
Servo air_servo;
Servo ground_servo;

int pir_ground_pin = 2;
int pir_air_pin = 4;
int photoresistor_pin = A0;

int led_pin = 3;
int buzzer_pin = 5;

// == Variables ==
unsigned long previous_data_time = 0;
const long data_interval = 1000;

bool is_air_active = false;
bool is_ground_active = false;

int air_state = 1;
int ground_state = 1;


void setup()
{
  Serial.begin(9600);
  
  air_servo.attach(11);
  ground_servo.attach(10);
  
  pinMode(pir_ground_pin, INPUT);
  pinMode(pir_air_pin, INPUT);
  pinMode(photoresistor_pin, INPUT);
  
  pinMode(led_pin, OUTPUT);
  pinMode(buzzer_pin, OUTPUT);
  
  randomSeed(analogRead(A1));
  
  air_servo.write(0);
  ground_servo.write(0);
}

void loop() 
{
  unsigned long current_millis = millis();

  if (current_millis - previous_data_time >= data_interval)
  {
    previous_data_time = current_millis;
    send_data();
  }
  
  // Listen for command from Raspberry Pi
  if (Serial.available() > 0){
    char incoming_command = Serial.read();
    Serial.print("=== Incoming Command: ");
    Serial.println(incoming_command);
    if (incoming_command == 'A' && !is_air_active){
      is_air_active = true;
    }
    
    else if (incoming_command == 'G' && !is_ground_active){
      is_ground_active = true;
    }
  }

  if (is_air_active){
    move_air_servo(current_millis);
  } else if (is_ground_active){
    move_ground_servo(current_millis);
  }
}

void send_data(){
  int light_value = analogRead(photoresistor_pin);
  int air_motion = digitalRead(pir_air_pin);
  int ground_motion = digitalRead(pir_ground_pin);
  
  // Sends data into Raspberry Pi in list format : (light, air, ground)
  Serial.print(light_value);
  Serial.print(","); 
  Serial.print(air_motion); // Prints 0 or 1
  Serial.print(","); 
  Serial.println(ground_motion);
}

void air_servo_end(){
  air_servo.write(0);
  is_air_active = false;
  air_state = 1;
}

void move_air_servo(unsigned long current_millis){
  static unsigned long previous_air_time = 0;
  static int air_wait_time = 0;
  static int air_jitter_count = 0;
  static int air_max_jitters = 0;
  static int air_current_pos = 0;

  if (current_millis - previous_air_time >= air_wait_time){
    previous_air_time = current_millis;

    switch (air_state){
      case 1: // Points to the sky and initialize
        // Resets
        ground_servo_end();
        air_jitter_count = 0;

        // Starting Value
        air_wait_time = 1000;
        air_max_jitters = random(2, 5);
        air_servo.write(90);
        air_state = 2;
        break;

      case 2: // Starting position
        air_current_pos = random(45, 121);
        air_servo.write(air_current_pos);
        air_wait_time = random(500, 1000);
        air_state = 3;
        break;

      case 3: // Jittering right
        if (air_jitter_count < air_max_jitters){
          air_servo.write(air_current_pos - random(10, 21));
          air_wait_time = random(500, 1000);
          air_state = 4;
        } else {
          air_state = 5;
          air_wait_time = 0;
        }
        break;
      
      case 4: // Jittering left 
        air_servo.write(air_current_pos + random(20, 41));
        air_wait_time = random(500, 1000);
        air_jitter_count++;
        air_state = 3;
        break;

      case 5: // Go to default position
        air_servo_end();
        break;
    }
  }
}

void ring_buzzer(){
  tone(buzzer_pin, random(2000, 4000));
}

void ground_servo_end(){
  ground_servo.write(90);
  is_ground_active = false;
  ground_state = 1;
  digitalWrite(led_pin, LOW);
}

void move_ground_servo(unsigned long current_millis){
  static unsigned long previous_ground_time = 0;
  static int ground_wait_time = 0;
  static int ground_jitter_count = 0;
  static int ground_max_jitters = 0;
  static int ground_current_pos = 0;
  static int direction = 0;
  static int move_angle = 0;
  
  if (current_millis - previous_ground_time >= ground_wait_time){
    digitalWrite(led_pin, LOW);
    noTone(buzzer_pin);
    previous_ground_time = current_millis;

    switch (ground_state){
      case 1:{
        // Resets
        air_servo_end();

        // Starting Position
        ground_current_pos = random(45, 121);
        ground_servo.write(ground_current_pos);

        // Get a direction
        direction = random(0,2);
        int available_angle;
        int offset = 10;

        // Get available angle to turn
        if (direction == 0){
          available_angle = ground_current_pos - offset;
        } else {
          available_angle = 180 - ground_current_pos - offset;
        }

        // Calculate amount of angle movement
        ground_max_jitters = random(2, 5);
        move_angle = available_angle / ground_max_jitters;
        ground_jitter_count = 0;

        ground_wait_time = random(500, 1000);
        ground_state = 2;
        ring_buzzer();
        break;
      }

      case 2: // Sweeping
        if (ground_jitter_count < ground_max_jitters){
          if (direction == 0){
            ground_current_pos -= move_angle;
          } else {
            ground_current_pos += move_angle;
          }

          ground_servo.write(ground_current_pos);
          ground_wait_time = random(500,1000);
          ground_jitter_count++;
        } else {
          ground_state = 3;
          ground_wait_time = 0;
        }
        ring_buzzer();
        break;
      
      case 3: // Go to default position
        ground_servo_end();
        break;
    }
  }
  else{
    digitalWrite(led_pin, HIGH);
  }
}

