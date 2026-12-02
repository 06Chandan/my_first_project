#define TRIG_PIN 5
#define ECHO_PIN 18

unsigned long duration;
float distanceCM;
float distanceM;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  Serial.println();
  Serial.println("==============================");
  Serial.println(" ESP32 RCWL-1655 DISTANCE METER");
  Serial.println("==============================");

  delay(1000);
}

void loop() {

  // Send trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Receive echo pulse
  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    Serial.println("No object detected / No Echo");
  }
  else {

    // Calculate distance
    distanceCM = duration * 0.0343 / 2.0;

    // Convert centimetres to metres
    distanceM = distanceCM / 100.0;

    Serial.println("------------------------------");

    Serial.print("Object Distance: ");
    Serial.print(distanceCM, 2);
    Serial.println(" cm");

    Serial.print("Object Distance: ");
    Serial.print(distanceM, 3);
    Serial.println(" m");

  }

  delay(4000);
}