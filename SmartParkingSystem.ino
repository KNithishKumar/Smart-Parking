#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // try 0x3F if the screen stays blank
Servo myservo;

const int IR1 = 2;          // entry sensor
const int IR2 = 3;          // exit sensor
const int TOTAL_SLOTS = 6;
int Slot = TOTAL_SLOTS;     // free slots
int flag1 = 0;
int flag2 = 0;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  myservo.attach(4);
  myservo.write(100);       // gate closed

  lcd.setCursor(0, 0);
  lcd.print("    SMART    ");
  lcd.setCursor(0, 1);
  lcd.print(" PARKING SYSTEM ");
  delay(2000);
  lcd.clear();
}

void loop() {
  if (digitalRead(IR1) == LOW && flag1 == 0) {
    if (Slot > 0) {
      flag1 = 1;
      if (flag2 == 0) { myservo.write(0); Slot--; }
    } else {
      lcd.setCursor(0, 0);
      lcd.print("    SORRY :(    ");
      lcd.setCursor(0, 1);
      lcd.print("  Parking Full  ");
      delay(3000);
      lcd.clear();
    }
  }

  // ignore the exit sensor when the lot is already empty
  if (digitalRead(IR2) == LOW && flag2 == 0 && (flag1 == 1 || Slot < TOTAL_SLOTS)) {
    flag2 = 1;
    if (flag1 == 0) { myservo.write(0); Slot++; }
  }

  if (flag1 == 1 && flag2 == 1) {
    delay(1000);
    myservo.write(100);
    flag1 = 0;
    flag2 = 0;
  }

  lcd.setCursor(0, 0);
  lcd.print("    WELCOME!    ");
  lcd.setCursor(0, 1);
  lcd.print("Slot(s) Left: ");
  lcd.print(Slot);
}
