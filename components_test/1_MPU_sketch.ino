#include <Wire.h>

const int MPU_ADDR = 0x69;

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);
  
  Wire.begin();
  Wire.setClock(400000);  // 400kHz I2C
  
  // Wake up MPU
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);  // PWR_MGMT_1
  Wire.write(0x00);  // Clear sleep
  Wire.endTransmission();
  
  // Configure accelerometer (±8g)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1C);  // ACCEL_CONFIG
  Wire.write(0x10);  // ±8g
  Wire.endTransmission();
  
  // Configure gyro (±500°/s)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1B);  // GYRO_CONFIG
  Wire.write(0x08);  // ±500°/s
  Wire.endTransmission();
  
  delay(100);
  Serial.println("MPU6500 Ready!");
}

void loop() {
  // Read accelerometer
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6);
  
  int16_t ax = (Wire.read() << 8) | Wire.read();
  int16_t ay = (Wire.read() << 8) | Wire.read();
  int16_t az = (Wire.read() << 8) | Wire.read();
  
  // Read gyroscope
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x43);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6);
  
  int16_t gx = (Wire.read() << 8) | Wire.read();
  int16_t gy = (Wire.read() << 8) | Wire.read();
  int16_t gz = (Wire.read() << 8) | Wire.read();
  
  // Read temperature
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x41);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 2);
  
  int16_t temp_raw = (Wire.read() << 8) | Wire.read();
  float temp = (temp_raw / 333.87) + 21.0;
  
  // Convert to physical units
  float accel_x = ax / 4096.0;  // ±8g range
  float accel_y = ay / 4096.0;
  float accel_z = az / 4096.0;
  
  float gyro_x = gx / 65.5;  // ±500°/s range
  float gyro_y = gy / 65.5;
  float gyro_z = gz / 65.5;
  
  Serial.print("AccelX:"); Serial.print(accel_x); Serial.print(",");
  Serial.print("AccelY:"); Serial.print(accel_y); Serial.print(",");
  Serial.print("AccelZ:"); Serial.print(accel_z); Serial.print(", ");
  
  Serial.print("GyroX:"); Serial.print(gyro_x); Serial.print(",");
  Serial.print("GyroY:"); Serial.print(gyro_y); Serial.print(",");
  Serial.print("GyroZ:"); Serial.print(gyro_z); Serial.print(", ");
  
  Serial.print("Temp:"); Serial.print(temp);
  Serial.println();
  
  delay(100);
}