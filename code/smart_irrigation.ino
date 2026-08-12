#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD Setup
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Pins
const int soilStartPin = A0;
const int soilEndPin = A1;
const int rainPin = 7;
const int relayPin = 6;
const int buzzerPin = 9;

// Settings
const int threshold = 30;  // Percentage threshold (adjustable)
bool pumpState = false;

void setup() {
  pinMode(relayPin, OUTPUT);
  pinMode(rainPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(relayPin, LOW); // Initially OFF
  digitalWrite(buzzerPin, LOW);
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  int startMoistureRaw = analogRead(soilStartPin);
  int endMoistureRaw = analogRead(soilEndPin);
  int startPercent = map(startMoistureRaw, 1023, 0, 0, 100);
  int endPercent = map(endMoistureRaw, 1023, 0, 0, 100);
  int rain = digitalRead(rainPin);

  // Display on LCD
  lcd.setCursor(0, 0);
  lcd.print("Start: ");
  lcd.print(startPercent);
  lcd.print("%   ");

  lcd.setCursor(0, 1);
  lcd.print("End:   ");
  lcd.print(endPercent);
  lcd.print("%   ");

  lcd.setCursor(0, 2);
  lcd.print("Rain: ");
  lcd.print(rain == LOW ? "YES " : "NO  ");

  delay(500);

  // Conditions
  if (rain == LOW) {
    // Raining: Pump OFF
    if (pumpState) {
      digitalWrite(relayPin, LOW);
      buzzer();
      pumpState = false;
    }
  } else {
    // No rain
    if (startPercent < threshold && !pumpState) {
      digitalWrite(relayPin, HIGH);
      buzzer();
      pumpState = true;
    }

    if (endPercent > threshold && pumpState) {
      digitalWrite(relayPin, LOW);
      buzzer();
      pumpState = false;
    }
  }

  delay(1000);
}

void buzzer() {
  digitalWrite(buzzerPin, HIGH);
  delay(1000);
  digitalWrite(buzzerPin, LOW);
}
