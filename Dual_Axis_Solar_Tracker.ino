#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const uint8_t LDR_TL = A0;
const uint8_t LDR_TR = A1;
const uint8_t LDR_BL = A2;
const uint8_t LDR_BR = A3;
const uint8_t AZ_PIN = 9;
const uint8_t EL_PIN = 10;
const uint8_t RAIN_PIN = 2;

const int TOLERANCE = 30;
const int STEP_DEG = 1;
const unsigned long LOOP_MS = 60;

const int AZ_MIN = 10, AZ_MAX = 170;
const int EL_MIN = 20, EL_MAX = 160;
const int AZ_HOME = 90, EL_HOME = 90;
const int EL_STOW = 90;

const int MIN_LIGHT = 150;

const int AZ_DIR = 1;
const int EL_DIR = 1;

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo azServo, elServo;
int azAngle = AZ_HOME;
int elAngle = EL_HOME;

void setup() {
  Serial.begin(9600);
  pinMode(RAIN_PIN, INPUT_PULLUP);

  azServo.attach(AZ_PIN);
  elServo.attach(EL_PIN);
  azServo.write(azAngle);
  elServo.write(elAngle);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Solar Tracker");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1500);
  lcd.clear();
}

void loop() {
  int tl = analogRead(LDR_TL);
  int tr = analogRead(LDR_TR);
  int bl = analogRead(LDR_BL);
  int br = analogRead(LDR_BR);
  bool raining = (digitalRead(RAIN_PIN) == LOW);

  int top = (tl + tr) / 2;
  int bottom = (bl + br) / 2;
  int left = (tl + bl) / 2;
  int right = (tr + br) / 2;
  int average = (tl + tr + bl + br) / 4;

  int elError = top - bottom;
  int azError = right - left;

  const char *status;

  if (raining) {
    status = "RAIN-STOW";
    elAngle = moveToward(elAngle, EL_STOW, EL_MIN, EL_MAX);
  } else if (average < MIN_LIGHT) {
    status = "DARK-HOLD";
  } else if (abs(azError) > TOLERANCE) {
    status = "MOVE-AZ";
    azAngle = constrain(azAngle + AZ_DIR * STEP_DEG * (azError > 0 ? 1 : -1), AZ_MIN, AZ_MAX);
  } else if (abs(elError) > TOLERANCE) {
    status = "MOVE-EL";
    elAngle = constrain(elAngle + EL_DIR * STEP_DEG * (elError > 0 ? 1 : -1), EL_MIN, EL_MAX);
  } else {
    status = "ALIGNED";
  }

  azServo.write(azAngle);
  elServo.write(elAngle);

  lcd.setCursor(0, 0);
  lcd.print("Az:");
  lcd.print(azAngle);
  lcd.print(" El:");
  lcd.print(elAngle);
  lcd.print("   ");
  lcd.setCursor(0, 1);
  lcd.print(status);
  lcd.print("        ");

  Serial.print("TL:"); Serial.print(tl);
  Serial.print(" TR:"); Serial.print(tr);
  Serial.print(" BL:"); Serial.print(bl);
  Serial.print(" BR:"); Serial.print(br);
  Serial.print(" | Az:"); Serial.print(azAngle);
  Serial.print(" El:"); Serial.print(elAngle);
  Serial.print(" | "); Serial.println(status);

  delay(LOOP_MS);
}

int moveToward(int current, int target, int minA, int maxA) {
  if (abs(target - current) <= STEP_DEG) return constrain(target, minA, maxA);
  return constrain(current + (target > current ? STEP_DEG : -STEP_DEG), minA, maxA);
}
