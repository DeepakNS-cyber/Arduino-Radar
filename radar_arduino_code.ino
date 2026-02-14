#include <Servo.h>

#define TRIG_PIN 9
#define ECHO_PIN 10
#define SERVO_PIN 6

#define GREEN_LED 3
#define RED_LED 11

Servo radarServo;

long duration;
int distance;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  radarServo.attach(SERVO_PIN);
  radarServo.write(90);   // center position

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  Serial.begin(9600);
  delay(1000); // system settle time
}

void loop() {

  // Sweep 30° to 150° (safe range, no stress)
  for (int angle = 30; angle <= 150; angle++) {
    scanAtAngle(angle);
  }

  for (int angle = 150; angle >= 30; angle--) {
    scanAtAngle(angle);
  }
}

void scanAtAngle(int angle) {
  radarServo.write(angle);
  delay(35);   // smooth + no jitter

  // Ultrasonic trigger
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 25000); // timeout added

  if (duration == 0) {
    // No echo received
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, LOW);
    return;
  }

  distance = duration * 0.034 / 2;

  // LED logic
  if (distance > 0 && distance <= 20) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
  }

  // Serial output for radar software (optional)
  Serial.print(angle);
  Serial.print(",");
  Serial.print(distance);
  Serial.print(".");
}
