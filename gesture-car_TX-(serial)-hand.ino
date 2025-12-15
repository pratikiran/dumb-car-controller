#include <Wire.h>
#include <SoftwareSerial.h>

// Bluetooth pins
const int BT_RX = 3;  // Connect to HC-05 TX
const int BT_TX = 2;  // Connect to HC-05 RX

// Create Bluetooth Serial object
SoftwareSerial BTSerial(BT_TX, BT_RX);

// MPU6050 class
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
      return 2;  // Forward command
    } else if (accelY_g < backwardThreshold) {
      return 0;  // Backward command
    }
    return 1;  // Stop command
  }
};

MPU6050_Movement mpu;

void setup() {
  Serial.begin(9600);
  Serial.println("=== TRANSMITTER: Nano + MPU6050 + Bluetooth ===");
  
  // Initialize Bluetooth
  BTSerial.begin(9600);
  Serial.println("Bluetooth Initialized!");
  
  // Initialize MPU6050
  if (mpu.begin()) {
    Serial.println("MPU6050 Initialized!");
  } else {
    Serial.println("MPU6050 Connection Failed!");
    while(1);
  }
  
  Serial.println("System Ready - Transmitting movement data via Bluetooth...");
  delay(1000);
}

void loop() {
  // Get movement from MPU6050
  int movement = mpu.getMovement();
  
  // Send movement data via Bluetooth
  BTSerial.print(movement);
  BTSerial.print("\n");  // Send newline for readStringUntil()
  
  // Debug output
  Serial.print("Sent: ");
  if (movement == 2) Serial.println("FORWARD (2)");
  else if (movement == 0) Serial.println("BACKWARD (0)");
  else Serial.println("STOP (1)");
  
  delay(100); // Send every 100ms
}
