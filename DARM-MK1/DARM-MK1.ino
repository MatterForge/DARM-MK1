
#include <Servo.h>

Servo servo0;
Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
Servo servo5;
Servo servo6;

// GRIPPER BUTTONS
#define LEFT 40
#define RIGHT 41

float servoAngle = 90.0;

// GRIPPER SPEED CONTROL
const unsigned long gripperInterval = 40;
unsigned long previousGripperTime = 0;
const float gripperStep = 1.0;

// SERIAL PRINT INTERVAL
const unsigned long printInterval = 250;
unsigned long previousPrintTime = 0;

// CONTROLLER POT PINS
int potPin[5] = {A0, A1, A2, A3, A4};

// POT VALUES CONSTRAINED
int potValConstrained[5];

// SERVO PULSES
int servoPulse[5];
int servoPulseFlipped[5];

// SMOOTHED SERVO PULSES
float servoPulseSmooth[5];
float servoPulsePrev[5];

float servoPulseFlippedSmooth[5];
float servoPulseFlippedPrev[5];


// ======================================
// SETUP
// ======================================

void setup() {

  Serial.begin(115200);

  // BUTTON SETUP
  pinMode(LEFT, INPUT_PULLUP);
  pinMode(RIGHT, INPUT_PULLUP);

  // READ INITIAL POTENTIOMETER POSITIONS
  setPulseFromPot();

  // INITIALIZE SMOOTHING
  initializeSmoothing();

  // ATTACH SERVOS AFTER INITIALIZING POSITIONS
  servo0.attach(2);
  servo1.attach(3);
  servo2.attach(4);
  servo3.attach(5);
  servo4.attach(6);
  servo5.attach(7);
  servo6.attach(8);

  // INITIAL GRIPPER POSITION
  servo6.write(servoAngle);

}


// ======================================
// MAIN LOOP
// ======================================

void loop() {

  // READ POTENTIOMETERS AND SMOOTH
  setPulseFromPot();

  // UPDATE ARM SERVOS
  writePulseToJoints();

  // UPDATE GRIPPER AT CONTROLLED SPEED
  updateGripper();

  // PRINT DEBUG VALUES PERIODICALLY
  if (millis() - previousPrintTime >= printInterval) {

    previousPrintTime = millis();

    printAllPotValConstrained();

  }

}


// ======================================
// READ POTENTIOMETERS AND CALCULATE PULSES
// ======================================

void setPulseFromPot() {

  // WAIST
  potValConstrained[0] = constrain(analogRead(potPin[0]), 0, 700);

  servoPulse[0] = map(potValConstrained[0], 0, 700, 2550, 550);


  // SHOULDER
  potValConstrained[1] = constrain(analogRead(potPin[1]), 0, 700);

  servoPulse[1] = map(potValConstrained[1], 0, 700, 490, 2450);

  servoPulseFlipped[1] = map(potValConstrained[1], 700, 0, 540, 2530);


  // ELBOW
  potValConstrained[2] = constrain(analogRead(potPin[2]), 0, 700);

  servoPulse[2] = map(potValConstrained[2], 700, 0, 2360, 400);

  servoPulseFlipped[2] = map(potValConstrained[2], 0, 700, 2390, 420);


  // WRIST
  potValConstrained[3] = constrain(analogRead(potPin[3]), 0, 600);

  servoPulse[3] = map(potValConstrained[3], 0, 600, 2400, 400);


  // APPLY SMOOTHING
  smooth();

}


// ======================================
// SMOOTHING INITIALIZATION
// ======================================

void initializeSmoothing() {

  // WAIST, SHOULDER, ELBOW, WRIST
  for (int i = 0; i < 4; i++) {

    servoPulsePrev[i] = servoPulse[i];

    servoPulseSmooth[i] = servoPulse[i];

  }


  // FLIPPED SHOULDER AND ELBOW
  for (int i = 1; i <= 2; i++) {

    servoPulseFlippedPrev[i] = servoPulseFlipped[i];

    servoPulseFlippedSmooth[i] = servoPulseFlipped[i];

  }

}


// ======================================
// SMOOTHING FUNCTION
// ======================================

void smooth() {

  // WAIST
  servoPulseSmooth[0] =
    (servoPulse[0] * 0.045) +
    (servoPulsePrev[0] * 0.955);

  servoPulsePrev[0] = servoPulseSmooth[0];


  // SHOULDER
  servoPulseSmooth[1] =
    (servoPulse[1] * 0.045) +
    (servoPulsePrev[1] * 0.955);

  servoPulsePrev[1] = servoPulseSmooth[1];


  // FLIPPED SHOULDER
  servoPulseFlippedSmooth[1] =
    (servoPulseFlipped[1] * 0.045) +
    (servoPulseFlippedPrev[1] * 0.955);

  servoPulseFlippedPrev[1] = servoPulseFlippedSmooth[1];


  // ELBOW
  servoPulseSmooth[2] =
    (servoPulse[2] * 0.045) +
    (servoPulsePrev[2] * 0.955);

  servoPulsePrev[2] = servoPulseSmooth[2];


  // FLIPPED ELBOW
  servoPulseFlippedSmooth[2] =
    (servoPulseFlipped[2] * 0.045) +
    (servoPulseFlippedPrev[2] * 0.955);

  servoPulseFlippedPrev[2] = servoPulseFlippedSmooth[2];


  // WRIST
  servoPulseSmooth[3] =
    (servoPulse[3] * 0.06) +
    (servoPulsePrev[3] * 0.94);

  servoPulsePrev[3] = servoPulseSmooth[3];

}


// ======================================
// WRITE PULSES TO SERVOS
// ======================================

void writePulseToJoints() {

  // WAIST
  servo0.writeMicroseconds(servoPulseSmooth[0]);


  // SHOULDER
  servo1.writeMicroseconds(servoPulseSmooth[1]);

  servo2.writeMicroseconds(servoPulseFlippedSmooth[1]);


  // ELBOW
  servo3.writeMicroseconds(servoPulseSmooth[2]);

  servo4.writeMicroseconds(servoPulseFlippedSmooth[2]);


  // WRIST
  servo5.writeMicroseconds(servoPulseSmooth[3]);

}


// ======================================
// GRIPPER SPEED CONTROL
// ======================================

void updateGripper() {

  if (millis() - previousGripperTime >= gripperInterval) {

    previousGripperTime = millis();

    if (digitalRead(LEFT) == LOW) {

      servoAngle += gripperStep;

    }

    if (digitalRead(RIGHT) == LOW) {

      servoAngle -= gripperStep;

    }

    servoAngle = constrain(servoAngle, 0, 180);

    servo6.write(servoAngle);

  }

}


// ======================================
// PRINT POTENTIOMETER VALUES
// ======================================

void printAllPotValConstrained() {

  Serial.print("Waist: ");
  Serial.print(potValConstrained[0]);

  Serial.print(" Shoulder: ");
  Serial.print(potValConstrained[1]);

  Serial.print(" Elbow: ");
  Serial.print(potValConstrained[2]);

  Serial.print(" Wrist: ");
  Serial.print(potValConstrained[3]);

  Serial.print(" Gripper: ");
  Serial.println(servoAngle);

}
