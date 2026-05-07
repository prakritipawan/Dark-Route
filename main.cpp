/*
  Project AEGIS
  Autonomous Emergency Grid & Integrated Shelter

  Beginner-Friendly Functional Prototype
  Team: A-P-A Verse
*/

#include <Servo.h>
#include <LiquidCrystal_I2C.h>

// ----------------------
// COMPONENT PINS
// ----------------------

int waterSensor = 34;

int orangeLED = 4;
int redLED = 5;

int buzzer = 13;

int sosButton = 19;

int fan = 18;

Servo boothDoor;

// LCD Setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ----------------------
// SETUP
// ----------------------

void setup() {

  Serial.begin(115200);

  pinMode(orangeLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(buzzer, OUTPUT);

  pinMode(sosButton, INPUT_PULLUP);

  pinMode(fan, OUTPUT);

  boothDoor.attach(23);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("PROJECT AEGIS");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM START");

  delay(2000);

  lcd.clear();
}

// ----------------------
// MAIN LOOP
// ----------------------

void loop() {

  // Simulated Water Level
  int waterValue = analogRead(waterSensor);

  // Convert into percentage
  int waterLevel = map(waterValue, 0, 4095, 0, 100);

  Serial.print("Water Level: ");
  Serial.println(waterLevel);

  // Reset Outputs
  digitalWrite(orangeLED, LOW);
  digitalWrite(redLED, LOW);
  digitalWrite(buzzer, LOW);
  digitalWrite(fan, LOW);

  boothDoor.write(0);

  lcd.clear();

  // ----------------------
  // SAFE CONDITION
  // ----------------------

  if (waterLevel < 40) {

    lcd.setCursor(0, 0);
    lcd.print("STATUS: SAFE");

    lcd.setCursor(0, 1);
    lcd.print("Normal Level");
  }

  // ----------------------
  // WARNING LEVEL
  // ----------------------

  else if (waterLevel >= 40 && waterLevel < 70) {

    digitalWrite(orangeLED, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("WARNING ALERT");

    lcd.setCursor(0, 1);
    lcd.print("Water Rising");
  }

  // ----------------------
  // DANGER LEVEL
  // ----------------------

  else if (waterLevel >= 70 && waterLevel < 90) {

    digitalWrite(redLED, HIGH);

    digitalWrite(buzzer, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("DANGER ALERT");

    lcd.setCursor(0, 1);
    lcd.print("Move to Booth");
  }

  // ----------------------
  // CRITICAL LEVEL
  // ----------------------

  else if (waterLevel >= 90) {

    digitalWrite(redLED, HIGH);

    digitalWrite(buzzer, HIGH);

    digitalWrite(fan, HIGH);

    boothDoor.write(90);

    lcd.setCursor(0, 0);
    lcd.print("CRITICAL LEVEL");

    lcd.setCursor(0, 1);
    lcd.print("BOOTH OPENED");
  }

  // ----------------------
  // SOS BUTTON
  // ----------------------

  if (digitalRead(sosButton) == LOW) {

    Serial.println("SOS ALERT SENT");

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("SOS ACTIVATED");

    lcd.setCursor(0, 1);
    lcd.print("Location Shared");

    digitalWrite(buzzer, HIGH);

    delay(2000);
  }

  delay(500);
}
