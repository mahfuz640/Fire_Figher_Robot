#include <Servo.h>
Servo myservo;

// Motor Driver Pin Definitions
int in1 = 3;  // Motor 1 Forward
int in2 = 5;  // Motor 1 Backward
int in3 = 6;  // Motor 2 Forward
int in4 = 9;  // Motor 2 Backward

// Relay Pin for Water Pump
int relay = 7;

// Flame Sensor Pins
int flame_f = 2;   // Front Sensor
int flame_r = 12;  // Right Sensor
int flame_l = 4;   // Left Sensor

void setup() {
  Serial.begin(9600);

  // Motor Driver Pins
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // Relay and Flame Sensor Pins
  pinMode(relay, OUTPUT);
  pinMode(flame_f, INPUT);
  pinMode(flame_r, INPUT);
  pinMode(flame_l, INPUT);

  // Attach Servo Motor
  myservo.attach(8);
  myservo.write(90);  // Initialize servo at neutral position
}

void loop() {
  // Read Flame Sensors
  int flame_forward = digitalRead(flame_f);
  int flame_right = digitalRead(flame_r);
  int flame_left = digitalRead(flame_l);

  // Flame Detected in Front
  if (flame_forward == LOW && flame_right == HIGH && flame_left == HIGH) {
    moveForward();
    delay(200);  // Wait for the robot to turn
    stopMotors();
    swipeServo();
    Serial.println("Flame detected in front");

    // Flame Detected on Right
  } else if (flame_forward == HIGH && flame_right == LOW && flame_left == HIGH) {
    turnRight();
    delay(200);  
    Serial.println("Flame detected on the right");

    // Flame Detected on Left
  } else if (flame_forward == HIGH && flame_right == HIGH && flame_left == LOW) {
    turnLeft();
   delay(200);  
    Serial.println("Flame detected on the left");

    // No Flame Detected
  } else {
    stopMotors();
    deactivatePump();
    Serial.println("No flame detected");

  }
}

// Function to Move Forward
void moveForward() {
 
 digitalWrite(in1, LOW);  // Adjust speed as needed
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);}

// Function to Turn Left
void turnLeft() {
  digitalWrite(in1, HIGH);  // Adjust speed as needed
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

// Function to Turn Right
void turnRight() {
  digitalWrite(in1,LOW );  // Adjust speed as needed
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

// Function to Stop Motors
void stopMotors() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

// Function to Activate Pump and Rotate Servo
void activatePump(int angle) {
  digitalWrite(relay, HIGH);  // Turn on pump
  myservo.write(angle);       // Rotate servo to extinguish flame
  delay(1000);                // Allow time for the water to spray
}

// Function to Deactivate Pump
void deactivatePump() {
  digitalWrite(relay, LOW);  // Turn off pump
  myservo.write(90);         // Reset servo to neutral position
}

// Function to Perform Servo Swipe and Activate Pump
void swipeServo() {
  digitalWrite(relay, HIGH);  // Turn on the pump
  for (int angle = 0; angle <= 180; angle += 10) {  // Sweep from 0 to 180
    myservo.write(angle);  // Rotate servo
    delay(100);            // Adjust speed of swipe
  }

  delay(500);  // Hold position for a while

  for (int angle = 180; angle >= 0; angle -= 10) {  // Sweep back from 180 to 0
    myservo.write(angle);  // Rotate servo
    delay(100);            // Adjust speed of swipe
  }
  digitalWrite(relay, LOW);  // Turn off the pump after swipe
}
