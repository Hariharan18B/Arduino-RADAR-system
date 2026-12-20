
#include <Servo.h>

Servo radarServo;

const int trigPin = 10;
const int echoPin = 11;
const int servoPin = 12;

long duration;
int distance;

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  distance = duration * 0.034 / 2;
  return distance;
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  radarServo.attach(servoPin);

  Serial.begin(9600);
}

void loop() {
  for (int angle = 15; angle <= 165; angle++) {
    radarServo.write(angle);
    delay(30);

    int measuredDistance = getDistance();

    Serial.print(angle);
    Serial.print(",");
    Serial.println(measuredDistance);
  }

  for (int angle = 165; angle >= 15; angle--) {
    radarServo.write(angle);
    delay(30);

    int measuredDistance = getDistance();

    Serial.print(angle);
    Serial.print(",");
    Serial.println(measuredDistance);
  }
}
