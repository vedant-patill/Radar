
#include <Servo.h>

#define TRIG_PIN 10
#define ECHO_PIN 11
#define SERVO_PIN 9
#define LED_PIN 13

Servo radarServo;

int distance;
int angle = 15;
int direction = 1;

const int detectionLimit = 25;
const int maxDistance = 150;

bool tracking = false;

int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return 400;
  }

  return duration * 0.0343 / 2;
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  radarServo.attach(SERVO_PIN);
  radarServo.write(angle);

  digitalWrite(LED_PIN, LOW);
}

void loop() {

  distance = getDistance();

  // OBJECT DETECTED
  if (distance > 0 && distance < detectionLimit) {

    tracking = true;
    digitalWrite(LED_PIN, HIGH);

    // Stop servo at detected angle
    radarServo.write(angle);

    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);

    delay(100);
  }

  // NO OBJECT WITHIN 25 CM
  else {

    tracking = false;
    digitalWrite(LED_PIN, LOW);

    // Continue radar scanning
    radarServo.write(angle);

    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);

    angle += direction * 2;

    if (angle >= 165) {
      angle = 165;
      direction = -1;
    }

    if (angle <= 15) {
      angle = 15;
      direction = 1;
    }

    delay(50);
  }
}
