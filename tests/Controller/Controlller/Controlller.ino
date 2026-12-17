#include <Servo.h>

Servo servo;

int servoPin = 4;
float servoAngle = 90.0;

int leftButton;
int rightButton;

#define LEFT 40
#define RIGHT 41

void setup() {
  Serial.begin(115200);
  servo.attach(servoPin);
  pinMode(LEFT, INPUT_PULLUP);
  pinMode(RIGHT, INPUT_PULLUP);
  servo.write(servoAngle);
}

void loop() {
  servoAngle = constrain(servoAngle, 0 ,180);
  if (digitalRead(LEFT) == LOW) {
    servoAngle = (servoAngle + 0.1);
    servo.write(servoAngle);
  }
  if (digitalRead(RIGHT) == LOW) {
    servoAngle = (servoAngle - 0.1);
    servo.write(servoAngle);
  }
  Serial.println(servoAngle);
}
