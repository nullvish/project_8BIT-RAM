#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ==========================================
// CYKA UNO - 8 BIT DYNAMIC RAM
// OLED VERSION - MANUAL READ, NO AUTO REFRESH
// ==========================================

// MEMORY PINS
const byte WL[8] = {2, 3, 4, 5, 6, 7, 8, 9};
const byte BL = 10;
const byte SA = 11;

// 74HC595 PINS
const byte DATA_PIN = 12;
const byte CLK_PIN = 13;
const byte LATCH_PIN = A0;

// OLED CONFIGURATION
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// SERIAL INPUT
char inputBuffer[4];
byte inputIndex = 0;
unsigned long lastInputTime = 0;

// ==========================================
// WRITE ONE BIT
// ==========================================

void writeBit(byte i, bool b) {

  pinMode(BL, OUTPUT);
  digitalWrite(BL, b ? HIGH : LOW);

  digitalWrite(WL[i], HIGH);
  delayMicroseconds(100);

  digitalWrite(WL[i], LOW);

  digitalWrite(BL, LOW);
  pinMode(BL, INPUT);
}

// ==========================================
// READ ONE BIT AND RESTORE
// ==========================================

bool readBit(byte i) {

  pinMode(BL, OUTPUT);
  digitalWrite(BL, LOW);

  delayMicroseconds(20);

  pinMode(BL, INPUT);

  digitalWrite(WL[i], HIGH);

  delayMicroseconds(30);

  bool v = digitalRead(SA);

  // Restore sensed value
  pinMode(BL, OUTPUT);
  digitalWrite(BL, v ? HIGH : LOW);

  delayMicroseconds(100);

  digitalWrite(WL[i], LOW);

  digitalWrite(BL, LOW);
  pinMode(BL, INPUT);

  return v;
}

// ==========================================
// WRITE 8-BIT NUMBER
// ==========================================

void writeNumber(byte n) {

  for (byte i = 0; i < 8; i++) {
    writeBit(i, (n >> i) & 1);
  }
}

// ==========================================
// READ 8-BIT NUMBER
// ==========================================

byte readNumber() {

  byte n = 0;

  for (byte i = 0; i < 8; i++) {

    if (readBit(i)) {
      n |= (1 << i);
    }
  }

  return n;
}

// ==========================================
// LED OUTPUT
// ==========================================

void updateLEDs(byte n) {

  digitalWrite(LATCH_PIN, LOW);

  shiftOut(DATA_PIN, CLK_PIN, MSBFIRST, n);

  digitalWrite(LATCH_PIN, HIGH);
}

// ==========================================
// OLED OUTPUT
// ==========================================

void showOutput(byte n) {

  updateLEDs(n);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // TITLE
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("CYKA UNO | 8-BIT RAM");

  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  // DECIMAL VALUE
  display.setCursor(0, 19);
  display.print("DECIMAL:");

  display.setTextSize(2);
  display.setCursor(75, 16);
  display.print(n);

  // BINARY VALUE
  display.setTextSize(1);
  display.setCursor(0, 43);
  display.print("BINARY:");

  display.setCursor(0, 54);

  for (int i = 7; i >= 0; i--) {
    display.print((n >> i) & 1);
    display.print(" ");
  }

  display.display();
}

// ==========================================
// MANUAL MEMORY READ
// ==========================================

byte manualRead() {

  byte n = readNumber();

  showOutput(n);

  return n;
}

// ==========================================
// STORE SERIAL INPUT
// ==========================================

void storeInput() {

  if (inputIndex == 0) return;

  inputBuffer[inputIndex] = '\0';

  int n = 0;

  for (byte i = 0; i < inputIndex; i++) {
    n = n * 10 + (inputBuffer[i] - '0');
  }

  if (n <= 255) {

    writeNumber((byte)n);

    showOutput((byte)n);

    Serial.print("SUCCESS! Stored: ");
    Serial.println(n);

  } else {

    Serial.println("ERROR: Enter 0 to 255.");
  }

  inputIndex = 0;
}

// ==========================================
// SERIAL INPUT PROCESSING
// ==========================================

void processInput(char c) {

  // MANUAL READ COMMAND
  if ((c == 'r' || c == 'R') && inputIndex == 0) {

    byte n = manualRead();

    Serial.print("Memory value: ");
    Serial.println(n);

    return;
  }

  // NEWLINE
  if (c == '\n' || c == '\r') {

    storeInput();

    return;
  }

  // NUMBERS
  if (c >= '0' && c <= '9') {

    if (inputIndex < 3) {

      inputBuffer[inputIndex++] = c;

      lastInputTime = millis();

    } else {

      inputIndex = 0;

      Serial.println("Maximum 3 digits allowed.");
    }
  }
}

// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(9600);

  // WORD LINES
  for (byte i = 0; i < 8; i++) {

    pinMode(WL[i], OUTPUT);
    digitalWrite(WL[i], LOW);
  }

  // BIT LINE AND SENSE AMPLIFIER
  pinMode(BL, INPUT);
  pinMode(SA, INPUT);

  // SHIFT REGISTER
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);

  digitalWrite(LATCH_PIN, LOW);

  // OLED INITIALIZATION
  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {

    Serial.println("OLED initialization failed!");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(12, 15);
  display.println("CYKA UNO");

  display.setTextSize(1);
  display.setCursor(18, 42);
  display.println("Initializing RAM...");

  display.display();

  // INITIALIZE MEMORY TO ZERO
  writeNumber(0);

  delay(500);

  showOutput(0);

  Serial.println("========================");
  Serial.println("      CYKA UNO RAM");
  Serial.println("========================");
  Serial.println("Enter 0-255 to STORE");
  Serial.println("Enter r to READ");
  Serial.println("Automatic refresh: OFF");
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  // SERIAL INPUT
  while (Serial.available() > 0) {

    char c = Serial.read();

    processInput(c);
  }

  // AUTO SUBMIT AFTER 400ms
  if (inputIndex > 0 &&
      millis() - lastInputTime >= 400) {

    storeInput();
  }
}

THIS IS THE CODE .
for this make me a liek firmware.c
and then some explanations or logic for this code
