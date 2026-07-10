#include <LiquidCrystal_I2C.h>

// Initialize I2C LCD (address 0x26 based on your screenshot, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x26, 16, 2);

// Pin Definitions
int redLED = 4;
int yellowLED = 9;
int greenLED = 10;
int button = 6;

// Counter variable
int count = 0;

void setup() {
  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Pin configurations
  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(button, INPUT_PULLUP); // Button pressed = LOW

  // Start condition: Traffic is Green
  digitalWrite(greenLED, HIGH);

  // Initial display setup
  lcd.setCursor(0, 0);
  lcd.print("Pedestrians:");
  lcd.setCursor(0, 1);
  lcd.print(count);
}

void loop() {
  // Check for button press
  if (digitalRead(button) == LOW) {
    
    // 1. Increase Count & Update LCD instantly
    count++;
    lcd.setCursor(0, 1);
    lcd.print("      "); // Clear old digits to prevent ghosting numbers
    lcd.setCursor(0, 1);
    lcd.print(count);

    // 2. GREEN -> YELLOW transition
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, HIGH);
    delay(2000);

    // 3. YELLOW -> RED transition (Pedestrians cross here)
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, HIGH);
    delay(6000); // 6-second pedestrian window

    // 4. RED -> YELLOW transition
    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, HIGH);
    delay(2000);

    // 5. YELLOW -> GREEN transition (Reset to normal state)
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, HIGH);

    // Short stabilization cooldown so a held button doesn't loop instantly
    delay(500); 
  }
}
