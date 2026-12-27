const int ldrPin = A0;
const int ledPin = 2;

void setup() {
  pinMode(ldrPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int lightStatus = digitalRead(ldrPin);
  Serial.print("Sensor State: ");
  Serial.println(lightStatus);

  // Flip to LOW if your module outputs 0 when dark
  if (lightStatus == LOW) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }

  delay(200);
}