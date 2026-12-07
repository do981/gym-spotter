const int trigPin = 9;
const int echoPin = 10;
const int tiltPin = 2;
const int potPin  = A0;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(tiltPin, INPUT_PULLUP); // interne pull-up: ingedrukt/gekanteld = LOW
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);          // 10 µs puls = meting starten
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000); // tijd van de echo in µs
  float cm = duration * 0.034 / 2;               // heen en terug, dus delen door 2

  Serial.print("Afstand: ");  Serial.print(cm);
  Serial.print(" cm | Tilt: "); Serial.print(digitalRead(tiltPin));
  Serial.print(" | Pot: ");   Serial.println(analogRead(potPin));
  delay(200);
}