#include "IRremote.h"
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

int receiverPin = 5;
IRrecv irrecv(receiverPin);
decode_results results;

//Time Delay
unsigned long currentTime = millis();
unsigned long previousTime = currentTime;
unsigned long delayTime = 0.0001;
int stepFlag = 0;

unsigned long currentTime2 = millis();
unsigned long previousTime2 = currentTime2;
unsigned long delayTime2 = 5000;

//POWER STATE
int isArmOn = 0;
int recordedActionSelection = 0;

//POWER PINS
int powerPin[2] = {3,2};
//CONTROLLER POT PINS
int potPin[5] = {A0,A1,A2,A3,A4};
//POT VALUES
int potVal[5];
// POT VALUES CONSTRAINED
int potValConstrained[5];
//SERVO PULSES
int servoPulse[5];
int servoPulseFlipped[5];

//CAPTURE ARRAYS
int armPos0[5];
int armPosFlipped0[5];
int armPos1[5];
int armPosFlipped1[5];
int armPos2[5];
int armPosFlipped2[5];

bool isRecord = false;
bool isPlay = false;
int indexRecord = 0;

const int moveCount = 10;
const int servoNumber = 5;
int movesServos[moveCount][servoNumber]; //max of 10 moves

void setup() {
  Serial.begin(115200); 
  pinMode(powerPin[1], OUTPUT);
  pinMode(powerPin[0], OUTPUT);
  digitalWrite(powerPin[0], HIGH);
  irrecv.enableIRIn();
  pwm.begin();
  pwm.setPWMFreq(60);
}

void loop() {
  currentTime = millis();
  printAllPotValConstrained();
  if(currentTime - previousTime >= delayTime) {
    previousTime = currentTime;
    if (irrecv.decode(&results)) {
      isArmOn = setArmPowerState();
      recordedActionSelection = setRecorderAction();
      irrecv.resume();
    }
    switch (isArmOn) {
      case 0:
        isArmOn = 0;
        break;
      case 1:
        setPulseFromPot();
        writePulseToJoints();
    }
  }
}

int setRecorderAction() {
  switch(results.value) {
  case 0xFF629D: // VOL UP
    record();
    break;
  case 0xFF02FD: // PLAY/PAUSE
    playCapturedPos(armPos0[0], armPos0[1], armPosFlipped0[1], armPos0[2], armPosFlipped0[2], armPos0[3], armPos0[4]);
    delay(1000);
    playCapturedPos(armPos1[0], armPos1[1], armPosFlipped1[1], armPos1[2], armPosFlipped1[2], armPos1[3], armPos1[4]);
    delay(1000);
    playCapturedPos(armPos2[0], armPos2[1], armPosFlipped2[1], armPos2[2], armPosFlipped2[2], armPos2[3], armPos2[4]);
    delay(1000);
  case 0xFF6897: // ZERO
    capturePos0(); 
  case 0xFF30CF: // ONE
    capturePos1();
  case 0xFF18E7: // TWO
    capturePos2();
  }
}

int setArmPowerState() {
  switch(results.value) {
  case 0xFFE21D: // FUNC/STOP
    isArmOn = 0;
    isRecord = false;
    setPowerStateLEDOff();
    return isArmOn;
  case 0xFFA25D: //POWER BUTTON
    isArmOn = 1;
    setPowerStateLEDOn();
    return isArmOn;
  }
}


void setPulseFromPot() {
  //WAIST
  potValConstrained[0] = constrain(analogRead(potPin[0]), 0, 600);
  servoPulse[0] = map(potValConstrained[0], 0, 600, 2400, 400);
  //SHOULDER
  potValConstrained[1] = constrain(analogRead(potPin[1]), 0, 600);
  servoPulse[1] = map(potValConstrained[1], 0, 600, 490, 2450);
  servoPulseFlipped[1] = map(potValConstrained[1], 600, 0, 540, 2530);
  //ELBOW
  potValConstrained[2] = constrain(analogRead(potPin[2]), 0, 600);
  servoPulse[2] = map(potValConstrained[2], 600,0, 400, 2360);
  servoPulseFlipped[2] = map(potValConstrained[2], 0,600, 420, 2390);
  //WRIST
  potValConstrained[3] = constrain(analogRead(potPin[3]), 0, 600);
  servoPulse[3] = map(potValConstrained[3], 0,600, 400, 2400);
  //GRIPPER
  servoPulse[4] = map(analogRead(potPin[4]), 0, 1023, 400, 2400);

  printAllPotValConstrained();
}

int writePulseToJoints() {
  //WAIST
  pwm.writeMicroseconds(0,servoPulse[0]);
  //SHOULDER
  pwm.writeMicroseconds(1,servoPulse[1]);
  pwm.writeMicroseconds(2,servoPulseFlipped[1]);
  //ELBOW
  pwm.writeMicroseconds(3,servoPulse[2]);
  pwm.writeMicroseconds(4,servoPulseFlipped[2]);
  //WRIST
  pwm.writeMicroseconds(5,servoPulse[3]);
  //GRIPPER
  pwm.writeMicroseconds(6,servoPulse[4]);
}

void capturePos0() {
  if (isRecord = true) {
    armPos0[0] = servoPulse[0];
    armPos0[1] = servoPulse[1];
    armPosFlipped0[1] = servoPulseFlipped[1];
    armPos0[2] = servoPulse[2];
    armPosFlipped0[2] = servoPulseFlipped[2];
    armPos0[3] = servoPulse[3];
    armPos0[4] = servoPulse[4];
    Serial.println("Position 0 saved");
  }
}
void capturePos1() {
  if (isRecord = true) {
    armPos1[0] = servoPulse[0];
    armPos1[1] = servoPulse[1];
    armPosFlipped1[1] = servoPulseFlipped[1];
    armPos1[2] = servoPulse[2];
    armPosFlipped1[2] = servoPulseFlipped[2];
    armPos1[3] = servoPulse[3];
    armPos1[4] = servoPulse[4];
    Serial.println("Position 1 saved");
  }
}
void capturePos2() {
  if (isRecord = true) {
    armPos2[0] = servoPulse[0];
    armPos2[1] = servoPulse[1];
    armPosFlipped2[1] = servoPulseFlipped[1];
    armPos2[2] = servoPulse[2];
    armPosFlipped2[2] = servoPulseFlipped[2];
    armPos2[3] = servoPulse[3];
    armPos2[4] = servoPulse[4];
    Serial.println("Position 2 saved");
  }
}

void playCapturedPos(int waist, int shoulder, int shoulderflipped, int elbow, int elbowflipped, int wrist, int gripper) {
  pwm.writeMicroseconds(0,waist);
  //SHOULDER
  pwm.writeMicroseconds(1,shoulder);
  pwm.writeMicroseconds(2,shoulderflipped);
  //ELBOW
  pwm.writeMicroseconds(3,elbow);
  pwm.writeMicroseconds(4,elbowflipped);
  //WRIST
  pwm.writeMicroseconds(5,wrist);
  //GRIPPER
  pwm.writeMicroseconds(6, gripper);
}


void printAllPotValConstrained() {
  Serial.print("Waist: ");Serial.print(potValConstrained[0]);
  Serial.print(" Shoulder: ");Serial.print(potValConstrained[1]);
  Serial.print(" Elbow: ");Serial.print(potValConstrained[2]);
  Serial.print(" Wrist: ");Serial.print(potValConstrained[3]);
  Serial.print(" Gripper: ");Serial.println(servoPulse[4]);
}

void printCapturedPos() {
  Serial.print("Waist: ");Serial.print(armPos0[0]);
  Serial.print("Shoulder: ");Serial.print(armPos0[1]);
  Serial.print("Elbow: ");Serial.print(armPos0[2]);
  Serial.print("Wrist: ");Serial.print(armPos0[3]);
  Serial.print("Gripper: ");Serial.println(armPos0[4]);
}

//PowerLED Handlers
void setPowerStateLEDOn() {
  digitalWrite(powerPin[1], HIGH);
  digitalWrite(powerPin[0], LOW);
  Serial.println("POWER: ON");
}
void setPowerStateLEDOff() {
  digitalWrite(powerPin[1], LOW);
  digitalWrite(powerPin[0], HIGH);
  Serial.println("POWER: OFF");
}

void record() {
  if (!isRecord) {
    isRecord = true;
    Serial.println("----START Record----");
  } else {
    isRecord = false;
  }
}


//case 0xFF629D: Serial.println("VOL+"); break;
//case 0xFF22DD: Serial.println("FAST BACK");    break;
//case 0xFF02FD: Serial.println("PAUSE");    break;
//case 0xFFC23D: Serial.println("FAST FORWARD");   break;
//case 0xFFE01F: Serial.println("DOWN");    break;
//case 0xFFA857: Serial.println("VOL-");    break;
//case 0xFF906F: Serial.println("UP");    break;
//case 0xFF9867: Serial.println("EQ");    break;
//case 0xFFB04F: Serial.println("ST/REPT");    break;
//case 0xFF6897: Serial.println("0");    break;
//case 0xFF30CF: Serial.println("1");    break;
//case 0xFF18E7: Serial.println("2");    break;
//case 0xFF7A85: Serial.println("3");    break;
//case 0xFF10EF: Serial.println("4");    break;
//case 0xFF38C7: Serial.println("5");    break;
//case 0xFF5AA5: Serial.println("6");    break;
//case 0xFF42BD: Serial.println("7");    break;
//case 0xFF4AB5: Serial.println("8");    break;
//case 0xFF52AD: Serial.println("9");    break;
//case 0xFFFFFFFF: Serial.println(" REPEAT");break;  
