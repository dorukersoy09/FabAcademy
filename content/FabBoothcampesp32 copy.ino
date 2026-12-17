/*
  Doruk Ersoy - Fab Bootcamp board
  Seeed Studio XIAO ESP32C6 + 2 LEDs + 4 buttons + I2C header

  ---------------------------------------------------------------
  WIRING (read from the KiCad layout)
  ---------------------------------------------------------------
    Part   XIAO pin   ESP32-C6 GPIO   Notes
    L1     D0         GPIO0           LED via R1 to GND  -> HIGH = on
    L2     D1         GPIO1           LED via R2 to GND  -> HIGH = on
    SW1    D6         GPIO16          switch to GND -> INPUT_PULLUP, pressed = LOW
    SW4    D7         GPIO17          switch to GND
    SW2    D8         GPIO19          switch to GND
    SW3    D9         GPIO20          switch to GND
    J1     GND, 3V3, D4 (SDA, GPIO22), D5 (SCL, GPIO23)

  ---------------------------------------------------------------
  WHAT THE DEMO DOES
  ---------------------------------------------------------------
    SW1 -> toggle LED 1
    SW2 -> toggle LED 2
    SW3 -> change LED mode: MANUAL -> BLINK BOTH -> ALTERNATE -> MANUAL ...
    SW4 -> scan the I2C bus on J1 and print any devices found
    Every press is printed to the Serial Monitor (115200 baud).

  ---------------------------------------------------------------
  ARDUINO IDE SETTINGS
  ---------------------------------------------------------------
    Boards Manager: "esp32 by Espressif Systems" version 3.x
    Board:          XIAO_ESP32C6
    USB CDC On Boot: Enabled   (so Serial goes over the USB-C cable)
*/

#include <Wire.h>

// If you see this error, the wrong board is selected in Tools > Board.
#if !defined(ARDUINO_ARCH_ESP32)
#error "Select Tools > Board > esp32 > XIAO_ESP32C6 (install 'esp32 by Espressif Systems' 3.x in Boards Manager)"
#endif

// ---------- Pins (raw ESP32-C6 GPIO numbers, XIAO name in the comment) ----------
// GPIO numbers work with any ESP32-C6 board setting, so no D0/D1 names needed.
const int LED1_PIN = 0;    // D0
const int LED2_PIN = 1;    // D1

const int NUM_BUTTONS = 4;
const int BUTTON_PINS[NUM_BUTTONS]  = { 16,    19,    20,    17    };   // D6, D8, D9, D7
const char* BUTTON_NAMES[NUM_BUTTONS] = { "SW1", "SW2", "SW3", "SW4" };

// ---------- Debounce settings ----------
const unsigned long DEBOUNCE_MS = 30;

bool          stableState[NUM_BUTTONS];   // debounced state (HIGH = released)
bool          lastReading[NUM_BUTTONS];   // raw reading from last loop
unsigned long lastChange[NUM_BUTTONS];    // time the raw reading last changed

// ---------- LED state ----------
const int MANUAL = 0, BLINK_BOTH = 1, ALTERNATE = 2;   // LED modes
const char* MODE_NAMES[] = { "MANUAL", "BLINK BOTH", "ALTERNATE" };
int mode = MANUAL;

bool led1On = false;
bool led2On = false;

const unsigned long BLINK_MS = 300;
unsigned long lastBlink = 0;
bool blinkPhase = false;

// -------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  // Wait up to 2 s for the Serial Monitor so the first lines are not lost
  unsigned long start = millis();
  while (!Serial && millis() - start < 2000) { delay(10); }

  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);

  for (int i = 0; i < NUM_BUTTONS; i++) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    stableState[i] = digitalRead(BUTTON_PINS[i]);
    lastReading[i] = stableState[i];
    lastChange[i]  = 0;
  }

  Wire.begin(22, 23);   // J1: SDA = D4 (GPIO22), SCL = D5 (GPIO23)

  Serial.println();
  Serial.println("=== Doruk's XIAO ESP32C6 board ===");
  Serial.println("SW1: toggle LED1 | SW2: toggle LED2 | SW3: change mode | SW4: I2C scan");

  startupBlink();
  scanI2C();
}

// -------------------------------------------------------------------------
void loop() {
  for (int i = 0; i < NUM_BUTTONS; i++) {
    if (buttonPressed(i)) {
      Serial.print(BUTTON_NAMES[i]);
      Serial.println(" pressed");
      handleButton(i);
    }
  }
  updateLeds();
}

// Returns true once per press (on the HIGH -> LOW edge, after debouncing)
bool buttonPressed(int i) {
  bool reading = digitalRead(BUTTON_PINS[i]);
  unsigned long now = millis();

  if (reading != lastReading[i]) {
    lastReading[i] = reading;
    lastChange[i]  = now;
  }

  if (now - lastChange[i] > DEBOUNCE_MS && reading != stableState[i]) {
    stableState[i] = reading;
    if (stableState[i] == LOW) return true;   // just pressed
  }
  return false;
}

void handleButton(int i) {
  switch (i) {
    case 0:  // SW1
      mode = MANUAL;
      led1On = !led1On;
      Serial.println(led1On ? "  LED1 ON" : "  LED1 OFF");
      break;

    case 1:  // SW2
      mode = MANUAL;
      led2On = !led2On;
      Serial.println(led2On ? "  LED2 ON" : "  LED2 OFF");
      break;

    case 2:  // SW3
      mode = (mode + 1) % 3;
      lastBlink = millis();
      blinkPhase = false;
      Serial.print("  Mode: ");
      Serial.println(MODE_NAMES[mode]);
      break;

    case 3:  // SW4
      scanI2C();
      break;
  }
}

void updateLeds() {
  if (mode == MANUAL) {
    digitalWrite(LED1_PIN, led1On ? HIGH : LOW);
    digitalWrite(LED2_PIN, led2On ? HIGH : LOW);
    return;
  }

  if (millis() - lastBlink >= BLINK_MS) {
    lastBlink = millis();
    blinkPhase = !blinkPhase;
  }

  if (mode == BLINK_BOTH) {
    digitalWrite(LED1_PIN, blinkPhase ? HIGH : LOW);
    digitalWrite(LED2_PIN, blinkPhase ? HIGH : LOW);
  } else {  // ALTERNATE
    digitalWrite(LED1_PIN, blinkPhase ? HIGH : LOW);
    digitalWrite(LED2_PIN, blinkPhase ? LOW : HIGH);
  }
}

// Quick visual check that both LEDs are soldered correctly
void startupBlink() {
  for (int k = 0; k < 3; k++) {
    digitalWrite(LED1_PIN, HIGH); digitalWrite(LED2_PIN, LOW);  delay(150);
    digitalWrite(LED1_PIN, LOW);  digitalWrite(LED2_PIN, HIGH); delay(150);
  }
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
}

// Looks for devices on J1 (D4 = SDA, D5 = SCL)
void scanI2C() {
  Serial.println("Scanning I2C bus on J1...");
  int found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("  Device found at 0x");
      if (addr < 16) Serial.print("0");
      Serial.println(addr, HEX);
      found++;
    }
  }
  if (found == 0) Serial.println("  No I2C devices found (nothing plugged into J1?)");
  else { Serial.print("  "); Serial.print(found); Serial.println(" device(s) found"); }
}
