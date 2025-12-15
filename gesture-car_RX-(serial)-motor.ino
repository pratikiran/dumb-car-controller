// HC-05 Bluetooth Module - Connect TX to pin 2, RX to pin 3
#include <SoftwareSerial.h>

// Bluetooth pins
const int BT_RX = 3;  // Connect to HC-05 TX
const int BT_TX = 2;  // Connect to HC-05 RX

// Create Bluetooth Serial object
SoftwareSerial BTSerial(BT_TX, BT_RX);

// Motor A connections (Left)
int enA = 10;
int in1 = 9;
int in2 = 8;

// Motor B connections (Right)
int enB = 5;
int in3 = 7;
int in4 = 6;

void setup() {
  // Initialize Serial Communication at 9600 bits per second
  Serial.begin(9600);
  Serial.println("Program Started: Initializing Motor Pins...");
  
  // Initialize Bluetooth Serial
  BTSerial.begin(9600);
  Serial.println("Bluetooth Initialized");
  
  // Set all the motor control pins to outputs
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  
  // Turn off motors - Initial state
  stopMotors();
  
  Serial.println("Setup Complete. Waiting for Bluetooth commands...");
  Serial.println("Commands: 1=Forward, 0=Stop, -1=Backward");
  delay(1000);
}

void loop() {
  // Check if data is available from Bluetooth
  if (BTSerial.available()) {
    String command = BTSerial.readStringUntil('\n');
    command.trim(); // Remove any whitespace
    
    Serial.print("Received command: ");
    Serial.println(command);
    
    // Process the command
    if (command == "2") {
      moveForward();
    } 
    else if (command == "1") {
      stopMotors();
    } 
    else if (command == "0") {
      moveBackward();
    }
    else {
      Serial.println("Unknown command. Use: 2, 1, or 0");
      BTSerial.println("Unknown command. Use: 2, 1, or 1");
    }
  }
}

// Move Forward
void moveForward() {
  Serial.println("Command: Moving FORWARD");
  BTSerial.println("Moving FORWARD");
  
  // Set motors to maximum speed
  analogWrite(enA, 255);
  analogWrite(enB, 255);
  
  // Forward direction
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

// Stop Motors
void stopMotors() {
  Serial.println("Command: STOPPING");
  BTSerial.println("STOPPING");
  
  // Turn off all motor pins
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

// Move Backward
void moveBackward() {
  Serial.println("Command: Moving BACKWARD");
  BTSerial.println("Moving BACKWARD");
  
  // Set motors to maximum speed
  analogWrite(enA, 255);
  analogWrite(enB, 255);
  
  // Backward direction
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}