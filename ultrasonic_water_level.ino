#define TRIG_PIN 5
#define ECHO_PIN 18

// CHANGE THESE TWO VALUES AFTER INSTALLATION
float EMPTY_DISTANCE = 180.0;  // Sensor to tank bottom when empty (cm)
float FULL_DISTANCE  = 25.0;   // Sensor to water when full (cm)

float distance;
float waterLevel;
float percentage;

unsigned long duration;

float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  Serial.println("ESP32 WATER LEVEL INDICATOR");
}

void loop() {

  distance = readDistance();

  if (distance < 0) {
    Serial.println("Sensor Error - No Echo");
    delay(1000);
    return;
  }

  // Calculate water level
  waterLevel = EMPTY_DISTANCE - distance;

  // Calculate percentage
  percentage =
    (waterLevel /
    (EMPTY_DISTANCE - FULL_DISTANCE)) * 100.0;

  // Limit percentage between 0 and 100
  percentage = constrain(percentage, 0, 100);

  Serial.println("-------------------------");

  Serial.print("Water Level: ");
  Serial.print(percentage, 1);
  Serial.println("%");

  Serial.print("Water Height: ");
  Serial.print(waterLevel, 1);
  Serial.println(" cm");

  Serial.print("Sensor Distance: ");
  Serial.print(distance, 1);
  Serial.println(" cm");

  // Water status
  if (distance <= FULL_DISTANCE) {
    Serial.println("STATUS: FULL");
  }
  else if (percentage >= 75) {
    Serial.println("STATUS: HIGH");
  }
  else if (percentage >= 40) {
    Serial.println("STATUS: MEDIUM");
  }
  else if (percentage > 0) {
    Serial.println("STATUS: LOW");
  }
  else {
    Serial.println("STATUS: EMPTY");
  }

  delay(1000);
}