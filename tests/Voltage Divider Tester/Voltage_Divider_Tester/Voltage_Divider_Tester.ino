#define cellPin A7
const float refVolts = 4.75;
int cellVal;
float dividedVolts;
float calculatedVolts;
int multiplierssss = 3;


void setup() {
  Serial.begin(115200);
}

void loop() {
  cellVal = analogRead(cellPinpin);
  dividedVolts = (((cellVal / 1023.0) * refVolts));
  calculatedVolts = (dividedVolts * multiplierssss);
  Serial.print("Pin Voltage: ");Serial.print(dividedVolts);
  Serial.print("   |   Calculated Voltage: ");Serial.println(calculatedVolts);
}
