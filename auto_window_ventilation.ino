#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Servo.h>

DHT dht(2, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo windowServo;

const float OPEN_TEMP  = 31.0;  // open at or above this
const float CLOSE_TEMP = 30.0;  // close at or below this
const int   CLOSED_ANGLE = 0;
const int   OPEN_ANGLE   = 90;

bool isOpen = false;

void setup() {
  lcd.init();
  lcd.backlight();
  dht.begin();
  windowServo.attach(9);
  windowServo.write(CLOSED_ANGLE);

  lcd.setCursor(0, 0);
  lcd.print("Auto Window");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
}

void loop() {
  float t = dht.readTemperature();

  if (isnan(t)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor error    ");
    delay(2000);
    return;
  }

  if (!isOpen && t >= OPEN_TEMP) {
    windowServo.write(OPEN_ANGLE);
    isOpen = true;
  } else if (isOpen && t <= CLOSE_TEMP) {
    windowServo.write(CLOSED_ANGLE);
    isOpen = false;
  }

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(t, 1);
  lcd.print(" C   ");

  lcd.setCursor(0, 1);
  lcd.print(isOpen ? "Window: OPEN    " : "Window: CLOSED  ");

  delay(2000);
}