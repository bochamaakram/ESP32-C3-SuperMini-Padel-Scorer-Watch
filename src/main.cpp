#include <LiquidCrystal.h>

// Pin assignments matching the ESP32-C3 SuperMini diagram
const int PIN_RS = 0;
const int PIN_E  = 1;
const int PIN_D4 = 5;
const int PIN_D5 = 6;
const int PIN_D6 = 7;
const int PIN_D7 = 8;

const int BTN_PLUS  = 4; // Blue button (+) -> GPIO4
const int BTN_MINUS = 3; // Red button (-)  -> GPIO3

LiquidCrystal lcd(PIN_RS, PIN_E, PIN_D4, PIN_D5, PIN_D6, PIN_D7);

// Padel scoring states
const char* pointLabels[] = {"0", "15", "30", "40"};
int pointIndex = 0; // 0=0, 1=15, 2=30, 3=40
int gamesWon   = 0;
int setsWon    = 0;

// Button debounce tracking
bool lastPlusState  = HIGH;
bool lastMinusState = HIGH;

void updateDisplay() {
  lcd.clear();
  
  // Row 0: Sets and Games (16 chars wide)
  // Example: "SET:0    GAMES:0"
  lcd.setCursor(0, 0);
  lcd.print("SET:");
  lcd.print(setsWon);
  lcd.setCursor(9, 0);
  lcd.print("GAME:");
  lcd.print(gamesWon);
  
  // Row 1: Points
  // Example: "PTS: 15"
  lcd.setCursor(0, 1);
  lcd.print("PTS: ");
  lcd.print(pointLabels[pointIndex]);
}

void scorePoint() {
  if (pointIndex < 3) {
    pointIndex++;
  } else {
    // Win game after 40
    pointIndex = 0;
    gamesWon++;
    
    // Win set after 6 games
    if (gamesWon >= 6) {
      gamesWon = 0;
      setsWon++;
    }
  }
  updateDisplay();
}

void decrementPoint() {
  if (pointIndex > 0) {
    pointIndex--;
  } else if (gamesWon > 0) {
    gamesWon--;
    pointIndex = 3; // Revert to 40
  } else if (setsWon > 0) {
    setsWon--;
    gamesWon = 5;   // Revert to game 5
    pointIndex = 3; // Revert to 40
  }
  updateDisplay();
}

void setup() {
  pinMode(BTN_PLUS, INPUT_PULLUP);
  pinMode(BTN_MINUS, INPUT_PULLUP);

  // Initialized for 16x2 LCD
  lcd.begin(16, 2);
  updateDisplay();
}

void loop() {
  int readingPlus  = digitalRead(BTN_PLUS);
  int readingMinus = digitalRead(BTN_MINUS);

  // Button (+) Pressed (Falling Edge)
  if (readingPlus == LOW && lastPlusState == HIGH) {
    scorePoint();
    delay(200); // Simple debounce & repeat guard
  }

  // Button (-) Pressed (Falling Edge)
  if (readingMinus == LOW && lastMinusState == HIGH) {
    decrementPoint();
    delay(200); // Simple debounce & repeat guard
  }

  lastPlusState  = readingPlus;
  lastMinusState = readingMinus;
}