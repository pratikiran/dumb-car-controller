// --- MOTOR PIN DEFINITIONS ---
// Left Motors (A)
int enA = 10;
int in1 = 9;
int in2 = 8;

// Right Motors (B)
int enB = 5;
int in3 = 7;
int in4 = 6;

// --- JOYSTICK PIN DEFINITIONS ---
int joyVert = A0; // Vertical axis for Forward/Backward

// Variables to read joystick
int yValue = 0;
int motorSpeed = 0;

void setup() {
  Serial.begin(9600); // Start serial communication

  // Set motor pins as output
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // Start with motors off
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  
  Serial.println("Joystick Control Ready.");
}

void loop() {
  // Read the Joystick Y-axis (A0)
  yValue = analogRead(joyVert);
  
  // Print value to Serial Monitor for debugging
  // Helps you see if "Forward" is 1023 or 0 on your specific joystick
  Serial.print("Joystick Y: ");
  Serial.print(yValue);

  // --- FORWARD LOGIC ---
  // If joystick is pushed UP (usually values > 550)
  if (yValue > 550) {
    // Map the joystick value (550 to 1023) to Motor Speed (0 to 150)
    motorSpeed = map(yValue, 550, 1023, 0, 150);
    
    Serial.print(" | Direction: FORWARD | Speed: ");
    Serial.println(motorSpeed);

    moveForward(motorSpeed);
  }
  
  // --- BACKWARD LOGIC ---
  // If joystick is pushed DOWN (usually values < 470)
  else if (yValue < 470) {
    // Map the joystick value (470 down to 0) to Motor Speed (0 to 150)
    // Note: We flip the mapping so pushing harder = faster
    motorSpeed = map(yValue, 470, 0, 0, 150);
    
    Serial.print(" | Direction: BACKWARD | Speed: ");
    Serial.println(motorSpeed);

    moveBackward(motorSpeed);
  }
  
  // --- STOP (DEADZONE) ---
  // If joystick is in the middle
  else {
    Serial.println(" | Direction: STOP");
    stopMotors();
  }
  
  delay(100); // Small delay for stability
}

// --- HELPER FUNCTIONS ---

void moveForward(int speed) {
  // Set speed
  analogWrite(enA, speed);
  analogWrite(enB, speed);
  
  // Left Motors Forward
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  
  // Right Motors Forward
  digitalWrite(in1, HIGH); // NOTE: Check wiring if this needs to be flipped
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void moveBackward(int speed) {
  // Set speed
  analogWrite(enA, speed);
  analogWrite(enB, speed);
  
  // Left Motors Backward
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  
  // Right Motors Backward
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void stopMotors() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  analogWrite(enA, 0);
  analogWrite(enB, 0);
}