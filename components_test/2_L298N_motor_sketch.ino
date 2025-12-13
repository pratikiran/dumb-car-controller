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

  // Set all the motor control pins to outputs
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  
  // Turn off motors - Initial state
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  
  Serial.println("Setup Complete. Entering Loop...");
  delay(1000); // Brief pause before starting
}

void loop() {
  directionControl();
  delay(1000);
}

// This function lets you control spinning direction of motors
void directionControl() {
  // Set motors to maximum speed
  analogWrite(enA, 255);
  analogWrite(enB, 255);

  // --- FORWARD ---
  Serial.println("Command: Moving FORWARD");
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  delay(2000);
  
  // --- STOP ---
  Serial.println("Command: STOPPING");
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  delay(1000);
  
  // --- BACKWARD ---
  Serial.println("Command: Moving BACKWARD");
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  delay(2000);
  
  // --- STOP BEFORE REPEATING ---
  Serial.println("Command: Cycle Complete. Waiting...");
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}