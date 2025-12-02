// IR sensor on A2, Stepper on pins 2,5,8

// Pins
const int STEP_PIN_X = 2;
const int DIR_PIN_X = 5;
const int ENABLE_PIN = 8;
const int SENSOR_PIN = A2;

// Stepper settings
const int STEPS_PER_REV = 200;
const int STEP_DELAY_US = 2000;

// Scanning settings
const int SCAN_ANGLE = 90;
const int ANGLE_INCREMENT = 1;

// Measure voltage at 2 known distances and fill these in:
const float VOLTAGE_AT_CLOSE = 2.8;  // Voltage at 50mm
const float DISTANCE_CLOSE = 50;     // mm
const float VOLTAGE_AT_FAR = 0.5;    // Voltage at 600mm
const float DISTANCE_FAR = 600;      // mm

void setup() {
  Serial.begin(115200);
  
  pinMode(STEP_PIN_X, OUTPUT);
  pinMode(DIR_PIN_X, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);
  digitalWrite(ENABLE_PIN, LOW);
  pinMode(SENSOR_PIN, INPUT);
  
  //Serial.println("Scanner Ready!");
  //Serial.println("Angle,Distance");
  delay(2000);
}

void loop() {
  scan(true);   
  delay(2000);
  moveSteps(50, false);  
  delay(2000);
}

void scan(bool clockwise) {
  int stepsPerMove = 1; //ANGLE_INCREMENT * STEPS_PER_REV / 360;
  int cumulativeSteps = 0;  
  
  digitalWrite(DIR_PIN_X, clockwise ? HIGH : LOW);
  
  for (int angle = 0; angle <= SCAN_ANGLE; angle += ANGLE_INCREMENT) {
    int currentAngle = clockwise ? angle : (SCAN_ANGLE - angle);
    
    float distance = getDistance();
    //Serial.print("Steps: ");
    Serial.print(cumulativeSteps); 
    Serial.print(",");
    //Serial.print("Distance: ");
    Serial.println(distance);
    

    if (angle < SCAN_ANGLE) {
      moveSteps(stepsPerMove, false);
      cumulativeSteps += stepsPerMove;
      delay(200);
    }
  }
}

void moveSteps(int steps, bool direction) {
  digitalWrite(DIR_PIN_X, direction);  
  for (int i = 0; i < steps; i++) {
    digitalWrite(STEP_PIN_X, HIGH);
    delayMicroseconds(STEP_DELAY_US);
    digitalWrite(STEP_PIN_X, LOW);
    delayMicroseconds(STEP_DELAY_US);
  }
}

float getDistance() {
  float voltage = analogRead(SENSOR_PIN) * (5.0 / 1023.0);
  
  float slope = (DISTANCE_FAR - DISTANCE_CLOSE) / (VOLTAGE_AT_FAR - VOLTAGE_AT_CLOSE);
  float distance = DISTANCE_CLOSE + slope * (voltage - VOLTAGE_AT_CLOSE);
  
  // Constrain to reasonable range
  if (distance < 20) distance = 20;
  if (distance > 800) distance = 800;
  
  return distance;
}
