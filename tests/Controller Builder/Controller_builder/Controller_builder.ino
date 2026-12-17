#include <Servo.h>

Servo servo0;
Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
Servo servo5;
Servo servo6;

#define cellPin A7
const float refVolts = 5.0;
int cellVal;
float dividedVolts;
float calculatedVolts;
int multiplierssss = 3;

#define RED 49
#define YELLOW 47
#define GREEN 45

#define LEFT 40
#define RIGHT 41
float servoAngle = 90.0;

//CONTROLLER POT PINS
int potPin[5] = {A0,A1,A2,A3,A4};
//POT VALUES
int potVal[5];
// POT VALUES CONSTRAINED
int potValConstrained[5];
//SERVO PULSES
int servoPulse[5];
int servoPulseFlipped[5];
//SMOOTHERS
int servoPulseSmooth[5];
int servoPulsePrev[5];

int servoPulseFlippedSmooth[5];
int servoPulseFlippedPrev[5];




void setup() {
  Serial.begin(115200);
  servo0.attach(2);
  servo1.attach(3);
  servo2.attach(4);
  servo3.attach(5);
  servo4.attach(6);
  servo5.attach(7);
  servo6.attach(8);
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(LEFT, INPUT_PULLUP);
  pinMode(RIGHT, INPUT_PULLUP);
  digitalWrite(RED, HIGH);
  digitalWrite(YELLOW, HIGH);
  digitalWrite(GREEN, HIGH);
  servo6.write(servoAngle);
}

void loop() {
  calculatePotToPulse();
  printAllPotPulses();
  moveJointByPulse();
}

void calculatePotToPulse() {
  //WAIST
  potValConstrained[0] = constrain(analogRead(potPin[0]), 0, 700);
  servoPulse[0] = map(potValConstrained[0], 0, 700, 2550, 550);
  
  //SHOULDER
  potValConstrained[1] = constrain(analogRead(potPin[1]), 0, 700);
  servoPulse[1] = map(potValConstrained[1], 0, 700, 490, 2450);
  servoPulseFlipped[1] = map(potValConstrained[1], 700, 0, 540, 2530);
  
  //ELBOW
  potValConstrained[2] = constrain(analogRead(potPin[2]), 0, 700);
  servoPulse[2] = map(potValConstrained[2], 700,0,2360,400);
  servoPulseFlipped[2] = map(potValConstrained[2], 0,700,2390,420);

  //WRIST
  potValConstrained[3] = constrain(analogRead(potPin[3]), 0, 600);
  servoPulse[3] = map(potValConstrained[3], 0,600, 2400, 400);

  smooth();
  
  cellVal = analogRead(cellPin);
  dividedVolts = (((cellVal / 1023.0) * refVolts));
  calculatedVolts = (dividedVolts * multiplierssss);
  Serial.print("Pin Voltage: ");Serial.print(dividedVolts);
  Serial.print("   |   Calculated Voltage: ");Serial.println(calculatedVolts);

  if (calculatedVolts > 8.2) {
    digitalWrite(RED, HIGH);
    digitalWrite(YELLOW, HIGH);
    digitalWrite(GREEN, HIGH);
  }
  else if (calculatedVolts < 8.1 && calculatedVolts > 7.6) {
    digitalWrite(RED, HIGH);
    digitalWrite(YELLOW, HIGH);
    digitalWrite(GREEN, LOW);
  }
  else if (calculatedVolts < 7.6 && calculatedVolts > 7.2) {
    digitalWrite(RED, HIGH);
    digitalWrite(YELLOW, LOW);
    digitalWrite(GREEN, LOW);
  }
}

int smooth() {
  //WAIST
  servoPulseSmooth[0] = (servoPulse[0] * 0.05) + (servoPulsePrev[0] * 0.95);
  servoPulsePrev[0] = servoPulseSmooth[0];
  
  //SHOULDER
  servoPulseSmooth[1] = (servoPulse[1] * 0.1) + (servoPulsePrev[1] * 0.9);
  servoPulsePrev[1] = servoPulseSmooth[1];
  servoPulseFlippedSmooth[1]= (servoPulseFlipped[1] * 0.02) + (servoPulseFlippedPrev[1] * 0.98);
  servoPulseFlippedPrev[1] = servoPulseFlippedSmooth[1];

//  //ELOBW
//  servoPulseSmooth[2] = (servoPulse[2] * 0.02) + (servoPulsePrev[2] * 0.98);
//  servoPulsePrev[2] = servoPulseSmooth[2];
//  servoPulseFlippedSmooth[2]= (servoPulseFlipped[2] * 0.02) + (servoPulseFlippedPrev[2] * 0.98);
//  servoPulseFlippedPrev[2] = servoPulseFlippedSmooth[2];
//  
//  //WRIST
//  servoPulseSmooth[3] = (servoPulse[3] * 0.02) + (servoPulsePrev[3] * 0.98);
//  servoPulsePrev[3] = servoPulseSmooth[3];
}


int moveJointByPulse() {
  //WAIST
  servo0.writeMicroseconds(servoPulseSmooth[0]);
  //SHOULDER
  servo1.writeMicroseconds(servoPulseSmooth[1]);
  servo2.writeMicroseconds(servoPulseFlippedSmooth[1]); 
  //ELBOW
  servo3.writeMicroseconds(servoPulse[2]);
  servo4.writeMicroseconds(servoPulseFlipped[2]); 
  //WRIST
  servo5.writeMicroseconds(servoPulse[3]);
  servoAngle = constrain(servoAngle, 0 ,180);
  if (digitalRead(LEFT) == LOW) {
    servoAngle = (servoAngle + 3);
    servo6.write(servoAngle);
  }
  if (digitalRead(RIGHT) == LOW) {
    servoAngle = (servoAngle - 3);
    servo6.write(servoAngle);
  }
}

void printAllPotValConstrained() {
  Serial.print("Waist: ");Serial.print(potValConstrained[0]);
  Serial.print(" Shoulder: ");Serial.print(potValConstrained[1]);
  Serial.print(" Elbow: ");Serial.print(potValConstrained[2]);
  Serial.print(" Wrist: ");Serial.print(potValConstrained[3]);
  Serial.print(" Gripper: ");Serial.print(potValConstrained[4]);
}


void printAllPotPulses() {
  Serial.print("Waist: ");Serial.print(servoPulseSmooth[0]);
  Serial.print(" Shoulder: ");Serial.print(servoPulseSmooth[1]);
  Serial.print(" Shoulder F: ");Serial.print(servoPulseFlippedSmooth[1]);
  Serial.print(" Elbow: ");Serial.print(servoPulse[2]);
  Serial.print(" Elbow F: ");Serial.print(servoPulseFlipped[2]);
  Serial.print(" Wrist: ");Serial.print(servoPulse[3]);
  Serial.print(" Gripper: ");Serial.print(servoAngle);
}
