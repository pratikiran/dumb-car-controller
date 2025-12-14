// MPU6050_Movement.h
#ifndef MPU6050_MOVEMENT_H
#define MPU6050_MOVEMENT_H
#include <Arduino.h>
#include <Wire.h>

class MPU6050_Movement {
private:
  const int MPU_ADDR = 0x68;
  float forwardThreshold;
  float backwardThreshold;
  int16_t accelX, accelY, accelZ;
  
public:
  MPU6050_Movement(float fwdThresh = 0.15, float bwdThresh = -0.15) {
    forwardThreshold = fwdThresh;
    backwardThreshold = bwdThresh;
  }
  
  bool begin() {
    Wire.begin();
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x6B);
    Wire.write(0);
    byte error = Wire.endTransmission(true);
    return (error == 0);
  }
  
  int getMovement() {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU_ADDR, 6, true);
    
    accelX = Wire.read() << 8 | Wire.read();
    accelY = Wire.read() << 8 | Wire.read();
    accelZ = Wire.read() << 8 | Wire.read();
    
    float accelY_g = accelY / 16384.0;
    
    if (accelY_g > forwardThreshold) {
      return 1;
    } else if (accelY_g < backwardThreshold) {
      return -1;
    }
    return 0;
  }
  
  void setThresholds(float fwd, float bwd) {
    forwardThreshold = fwd;
    backwardThreshold = bwd;
  }
};
#endif

// ====================================================
// Main Program: MPU6050 + Motor Control Integration
// ====================================================

// Motor A connections (Left)
int enA = 10;
int in1 = 9;
int in2 = 8;

// Motor B connections (Right)
int enB = 5;
int in3 = 7;
int in4 = 6;

// Motor speed (0-255)
int motorSpeed = 255;

// MPU6050 object
MPU6050_Movement mpu;

void setup() {
  Serial.begin(9600);
  Serial.println("Program Started: Initializing...");
  
  // Initialize motor pins
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  
  // Turn off motors initially
  stopMotors(); 
  Serial.println("Intialized Pins and in stop position.");
  
  // Initialize MPU6050
  if (mpu.begin()) {
    Serial.println("MPU6050 Initialized!");
  } else {
    Serial.println("MPU6050 Connection Failed!");
    while(1); // Stop here if sensor fails
  }
  
  Serial.println("Setup Complete. System Ready.");
  delay(1000);
}

void loop() {
  // Get movement from MPU6050
  int movement = mpu.getMovement();
  
  // Control motors based on MPU6050 reading
  if (movement == 1) {
    Serial.println("MPU: Forward Detected - Motors FORWARD");
    moveForward();
  } 
  else if (movement == -1) {
    Serial.println("MPU: Backward Detected - Motors BACKWARD");
    moveBackward();
  } 
  else {
    Serial.println("MPU: Stable - Motors STOP");
    stopMotors();
  }
  
  delay(1000); // Check sensor every 100ms
}

// Motor control functions
void moveForward() {
  analogWrite(enA, motorSpeed);
  analogWrite(enB, motorSpeed);
  
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void moveBackward() {
  analogWrite(enA, motorSpeed);
  analogWrite(enB, motorSpeed);
  
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void stopMotors() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}