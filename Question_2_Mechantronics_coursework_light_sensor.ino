// Pins
const int sensorD0 = 2;   // D0 from the digital light sensor
const int potPin   = A1;  // Potentiometer wiper
const int ledPin   = 9;   // LED on a PWM-capable pin

#include <LiquidCrystal.h>
 
const int rs = 12, en = 11, d4 = 6, d5 = 5, d6 = 4, d7 = 3;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  // Many LM393 boards are open-collector; pull-up helps stabilize D0.
  pinMode(sensorD0, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // Read digital light state
  int raw = digitalRead(sensorD0);
 
  // Pick the right polarity for your board:
  // Try LOW = dark first (common on many modules). If backwards, flip to HIGH = dark.
  bool isDark = (raw == HIGH);
  // If you find it's reversed, use:
  // bool isDark = (raw == HIGH);

  if (isDark) {
    // Read the potentiometer (0..1023), map to PWM (0..255)
    int pot = analogRead(potPin);
    int pwm = map(pot, 0, 1023, 0, 255);
    analogWrite(ledPin, pwm);
    Serial.print("Dark → LED PWM: ");
    Serial.println(pwm);
    lcd.clear();
    lcd.print(pwm); // Print the input characters to the LCD
  } else {
    // Bright: LED off
    analogWrite(ledPin, 0);
    Serial.println("Bright → LED OFF");
  }
  
}