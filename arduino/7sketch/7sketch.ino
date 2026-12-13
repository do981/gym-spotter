
//extra variabel(tier 2)
String command = "";






// ===== Pinnen =====
const int trigPin = 9;
const int echoPin = 10;
const int tiltPin = 2;
const int potPin = A0;
const int redPin = 5;
const int greenPin = 6;
const int bluePin = 7;
const int buzzerPin = 8;
const int buttonPin = 4;
// ===== Instellingen (later aanpasbaar vanaf het dashboard) =====
int lowMm = 100;    // onder deze afstand = onderste punt van de rep
int highMm = 200;   // boven deze afstand = bovenste punt van de rep

// ===== Toestand =====
long lastDistance = 0;   // laatste geldige afstand in mm
int reps = 0;
bool isUp = false;       // zijn we boven het hoge punt geweest?

unsigned long lastMeasure = 0;
unsigned long lastSend = 0;
unsigned long beepEnd = 0;  // tijdstip waarop de buzzer stopt

bool lastButtonState = HIGH;     // HIGH = niet ingedrukt (pull-up)
unsigned long lastButtonTime = 0; // voor debounce

// Meet één keer in mm; geeft 0 terug als er geen echo is
long readDistanceOnce() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  return duration * 343 / 2000;  // µs -> mm
}

// Meet en negeer ongeldige waarden
void updateDistance() {
  long d = readDistanceOnce();
  if (d >= 20 && d <= 4000) {
    lastDistance = d;
  }
}

// Tel een rep: omhoog voorbij highMm, daarna terug onder lowMm
void updateReps() {
  if (!isUp && lastDistance > highMm) {
    isUp = true;
  } else if (isUp && lastDistance < lowMm) {
    isUp = false;
    reps++;
    startBeep(100);
  }
}

// Start een piep zonder te blokkeren
void startBeep(int ms) {
  digitalWrite(buzzerPin, HIGH);
  beepEnd = millis() + ms;
}

// Zet de buzzer uit als de tijd om is
void updateBuzzer() {
  if (digitalRead(buzzerPin) == HIGH && millis() >= beepEnd) {
    digitalWrite(buzzerPin, LOW);
  }
}

// LED: rood bij scheef (slechte vorm), anders groen
void updateLed(bool tilted) {
  if (tilted) {
    analogWrite(redPin, 255);
    analogWrite(greenPin, 0);
  } else {
    analogWrite(redPin, 0);
    analogWrite(greenPin, 255);
  }
  digitalWrite(bluePin, LOW);
}

// Lees commando's van Node-RED: L:120 (lage drempel), H:200 (hoge drempel), RESET
void readCommands() {
  if (Serial.available() > 0) {
    command = Serial.readStringUntil('\n');
    command.trim();

    if (command.startsWith("L:")) {
      lowMm = command.substring(2).toInt();
    } else if (command.startsWith("H:")) {
      highMm = command.substring(2).toInt();
    } else if (command == "RESET") {
      reps = 0;
      isUp = false;
    }
  }
}

// Stuur één bericht naar Node-RED
void sendData(int tilt, int raw, int kg) {
  Serial.print("D:");  Serial.print(lastDistance);
  Serial.print(";T:"); Serial.print(tilt);
  Serial.print(";P:"); Serial.print(raw);
  Serial.print(";W:"); Serial.print(kg);
  Serial.print(";R:"); Serial.println(reps);
}

// Start een nieuwe set: reps terug naar 0 en een lange piep
void startNewSet() {
  reps = 0;
  isUp = false;
  startBeep(300);
}

// Leest de drukknop met debounce, zonder delay()
void checkButton() {
  bool state = digitalRead(buttonPin);
  // knop net ingedrukt (HIGH -> LOW) en minstens 200 ms sinds de vorige druk
  if (state == LOW && lastButtonState == HIGH && millis() - lastButtonTime > 200) {
    startNewSet();
    lastButtonTime = millis();
  }
  lastButtonState = state;
}




void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(tiltPin, INPUT_PULLUP);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  // zodat het nooit blokeert
  
  Serial.setTimeout(20);
pinMode(buttonPin, INPUT_PULLUP);


}


void loop() {
  unsigned long now = millis();
  readCommands();
 checkButton();
 
  // Afstand meten elke 50 ms
  if (now - lastMeasure >= 50) {
    lastMeasure = now;
    updateDistance();
    updateReps();
  }

  int tilt = digitalRead(tiltPin);
  updateLed(tilt == 1);
  updateBuzzer();

  // Bericht sturen elke 100 ms
  if (now - lastSend >= 100) {
    lastSend = now;
    int raw = analogRead(potPin);
    int kg = map(raw, 0, 1023, 10, 100);
    sendData(tilt, raw, kg);
  }
}
