#include <Servo.h>

Servo horizontal;  

int servohori = 90;            // البداية في المنتصف
int servohoriLimitHigh = 175;  // أقصى يمين
int servohoriLimitLow  = 5;    // أقصى شمال


int ldrLeft  = A0;  
int ldrRight = A3;

void setup() {
  horizontal.attach(2);
  horizontal.write(servohori);
  delay(1500);

  Serial.begin(9600);
}

void loop() {
  int leftValue  = analogRead(ldrLeft);
  int rightValue = analogRead(ldrRight);

  int tol = 20;   // الحساسية
  int dtime = 25; // سرعة الحركة

  int diff = leftValue - rightValue;

  if (abs(diff) > tol) {

    if (leftValue > rightValue) {
     
      servohori--;
      if (servohori < servohoriLimitLow) servohori = servohoriLimitLow;
    } else {

      servohori++;
      if (servohori > servohoriLimitHigh) servohori = servohoriLimitHigh;
    }

    horizontal.write(servohori);
  }

  // Debug
  Serial.print("L: ");
  Serial.print(leftValue);
  Serial.print("   R: ");
  Serial.print(rightValue);
  Serial.print("   Pos: ");
  Serial.println(servohori);

  delay(dtime);
}
