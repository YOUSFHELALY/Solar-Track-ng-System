#include <Servo.h>

Servo servo1;   // السيرفو الرئيسي المتحرك دايمًا عند الحاجة
Servo servo2;   // السيرفو المساعد يتحرك فقط لو الفرق كبير

int pos1 = 90;
int pos2 = 90;

int limitHigh = 175;
int limitLow  = 5;

int ldrLeft  = A0;
int ldrRight = A3;

void setup() {
  servo1.attach(4);
  servo2.attach(2);

  servo1.write(pos1);
  servo2.write(pos2);

  Serial.begin(9600);
  delay(1500);
}

void loop() {
  int leftValue  = analogRead(ldrLeft);
  int rightValue = analogRead(ldrRight);

  int diff = leftValue - rightValue;

  int tolSmall = 20;   // حساسية السيرفو الأول
  int tolBig   = 60;   // حساسية السيرفو الثاني (يتحرك بس عند فرق كبير)

  // -------- السيرفو 1 (دقيق) --------
  if (abs(diff) > tolSmall) {
    if (diff > 0) pos1--;
    else pos1++;

    pos1 = constrain(pos1, limitLow, limitHigh);
    servo1.write(pos1);
  }

  if (abs(diff) > tolBig) {
    if (diff > 0) pos2--;
    else pos2++;

    pos2 = constrain(pos2, limitLow, limitHigh);
    servo2.write(pos2);
  }

  // Debug
  Serial.print("L: "); Serial.print(leftValue);
  Serial.print(" R: "); Serial.print(rightValue);
  Serial.print(" D: "); Serial.print(diff);
  Serial.print(" | S1: "); Serial.print(pos1);
  Serial.print(" S2: "); Serial.println(pos2);

  delay(25);
}
