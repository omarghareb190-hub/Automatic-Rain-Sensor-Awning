#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

Servo canopyServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);
const int rainSensor = A0;
const int servoPin = 9;
const int RAIN_THRESHOLD = 600;
const int DRY_THRESHOLD = 750;

bool canopyOpen = false;
unsigned long rainTimer = 0;
unsigned long dryTimer = 0;

void setup() {
  Serial.begin(9600);
  canopyServo.attach(servoPin);
  canopyServo.write(0);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Laundry Canopy");
  lcd.setCursor(0, 1);
  lcd.print("System Started");
  delay(1500);
  lcd.clear();
  Serial.println("NO RAIN");
  Serial.println("CANOPY CLOSED");
  lcd.setCursor(0, 0);
  lcd.print("NO RAIN");
  lcd.setCursor(0, 1);
  lcd.print("CANOPY CLOSED");
}

void loop() {
  int rainValue = analogRead(rainSensor);
  Serial.print("Rain Value: ");
  Serial.println(rainValue);
  // RAIN DETECTED
  if (rainValue < RAIN_THRESHOLD) {
    dryTimer = 0;
    if (rainTimer == 0) {
      rainTimer = millis();
    }
    if (!canopyOpen && millis() - rainTimer >= 1500) {
      canopyServo.write(110);
      canopyOpen = true;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("RAINING");
      lcd.setCursor(0, 1);
      lcd.print("CANOPY OPEN");
      Serial.println("RAINING");
      Serial.println("CANOPY OPEN");
    }
  }
  // NO RAIN
  else if (rainValue > DRY_THRESHOLD) {
    rainTimer = 0;
    if (dryTimer == 0) {
      dryTimer = millis();
    }
    if (canopyOpen && millis() - dryTimer >= 10000) {
      canopyServo.write(0);
      canopyOpen = false;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("NO RAIN");
      lcd.setCursor(0, 1);
      lcd.print("CANOPY CLOSED");
      Serial.println("NO RAIN");
      Serial.println("CANOPY CLOSED");
    }
    else if (!canopyOpen) {
      lcd.setCursor(0, 0);
      lcd.print("NO RAIN         ");
      lcd.setCursor(0, 1);
      lcd.print("CANOPY CLOSED   ");
    }
  }
  // SENSOR STABILITY ZONE
  else {
    rainTimer = 0;
    dryTimer = 0;
  }
  delay(100);
}
