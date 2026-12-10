#include <Servo.h>

// ---- Pin assignments ----
const int tiltPin    = 2;
const int servoPin   = 6;
const int buzzerPin  = 8;
const int trigPin    = 9;
const int echoPin    = 10;
const int ledPin     = 13;

// ---- Behavior settings ----
const int proximityThresholdCm = 15;
const int gateOpenAngle   = 90;
const int gateClosedAngle = 0;

// Level that means "tilted" on tiltPin (with INPUT_PULLUP).
// LOW suits a pushbutton stand-in (pressed = LOW). An SW-520D ball switch is
// closed when upright and opens when tipped, so use HIGH for that part.
const int TILT_ACTIVE = LOW;

Servo gateServo;

void setup() {
  pinMode(tiltPin, INPUT_PULLUP);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  gateServo.attach(servoPin);
  gateServo.write(gateClosedAngle);

  Serial.begin(9600);
}

long readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout
  if (duration == 0) return 999; // nothing detected
  return duration * 0.0343 / 2;
}

void loop() {
  bool tiltTriggered = (digitalRead(tiltPin) == TILT_ACTIVE);
  long distanceCm = readDistanceCm();

  if (tiltTriggered) {
    // Highest priority: tampering alarm
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000);              // continuous tone
    gateServo.write(gateClosedAngle);   // lock shut
    Serial.println("ALARM: tilt detected");
  }
  else if (distanceCm <= proximityThresholdCm) {
    // Someone approaching
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1500, 150);        // short beep
    gateServo.write(gateOpenAngle);     // raise warning arm
    Serial.print("WARNING: object at ");
    Serial.print(distanceCm);
    Serial.println(" cm");
  }
  else {
    // All clear
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
    gateServo.write(gateClosedAngle);
    Serial.println("STATUS: clear");
  }

  delay(200);
}
