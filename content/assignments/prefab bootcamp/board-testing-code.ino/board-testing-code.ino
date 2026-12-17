/*
  Doruk Ersoy - Fab Bootcamp board: BOARD TEST
  Checks which parts respond, and prints the results in the Serial Monitor.

  HOW TO USE
    1. Tools > USB CDC On Boot: Enabled  (otherwise nothing is printed)
    2. Upload, then open Tools > Serial Monitor at 115200 baud
    3. Press RESET on the board and read the report
    4. Then touch the plates and watch the live numbers at the bottom

  WHAT IT TESTS
    - The OLED wires (SDA on D4, SCL on D5): are they shorted to GND?
    - The OLED itself: does it answer on the I2C bus? (also tries SDA/SCL swapped)
    - If found: draws a test picture on the screen
    - The touch pad: live readings on D0 and D2, so you can see which pin
      the plate is wired to and whether touching changes the number
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int SDA_PIN = 22;   // D4
const int SCL_PIN = 23;   // D5
const int PAD_PINS[]  = { 0, 2 };          // D0 and D2 (both analog pins)
const char* PAD_NAMES[] = { "D0", "D2" };

Adafruit_SSD1306 display(128, 64, &Wire, -1);
bool oledOk = false;
long baseline[2];                 // "not touched" value of D0 and D2
bool touched[2] = { false, false };
long readPin(int pin);            // defined further down
uint8_t oledAddr = 0;

void line() { Serial.println("----------------------------------------"); }

// Returns how many devices answered, and remembers an OLED-looking address.
int scanI2C(int sda, int scl, const char* label) {
  Wire.end();
  Wire.begin(sda, scl);
  Wire.setClock(100000);
  int found = 0;
  Serial.printf("I2C scan (%s): ", label);
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("0x%02X  ", a);
      found++;
      if (a == 0x3C || a == 0x3D) oledAddr = a;
    }
  }
  Serial.println(found ? "" : "nothing answered");
  return found;
}

void checkWireIdle(int pin, const char* name) {
  pinMode(pin, INPUT_PULLUP);
  delay(5);
  int v = digitalRead(pin);
  Serial.printf("  %s idle level: %s\n", name,
                v ? "HIGH (good)" : "LOW  <-- PROBLEM: this wire touches GND, or the OLED is wired backwards");
}

void setup() {
  Serial.begin(115200);
#if ARDUINO_USB_CDC_ON_BOOT
  Serial.setTxTimeoutMs(0);
#endif
  unsigned long start = millis();
  while (!Serial && millis() - start < 4000) delay(10);
  delay(500);

  Serial.println();
  line();
  Serial.println("  DORUK'S BOARD TEST");
  line();
  Serial.println("If you can read this, the XIAO and the USB cable work.");
  Serial.println();

  // ---- 1. OLED wires ----
  Serial.println("1) OLED wires");
  checkWireIdle(SDA_PIN, "SDA (D4)");
  checkWireIdle(SCL_PIN, "SCL (D5)");
  Serial.println();

  // ---- 2. Find the OLED ----
  Serial.println("2) Looking for the OLED");
  int normal = scanI2C(SDA_PIN, SCL_PIN, "SDA=D4, SCL=D5");
  if (oledAddr) {
    Serial.printf("  OLED FOUND at 0x%02X  :)\n", oledAddr);
  } else {
    int swapped = scanI2C(SCL_PIN, SDA_PIN, "swapped: SDA=D5, SCL=D4");
    if (oledAddr) {
      Serial.println("  OLED found, but SDA and SCL are SWAPPED.");
      Serial.println("  Fix: swap the two wires on D4 and D5.");
    } else if (normal == 0 && swapped == 0) {
      Serial.println("  OLED NOT FOUND. Check:");
      Serial.println("   - OLED VCC -> 3V3 and GND -> GND (is the OLED getting power?)");
      Serial.println("   - OLED SDA -> D4, SCL -> D5 (use the labels printed on the OLED)");
      Serial.println("   - every solder joint is shiny and no wire is loose");
    } else {
      Serial.println("  Something answered, but not at an OLED address (0x3C/0x3D).");
    }
  }

  // ---- 3. Draw on the OLED ----
  if (oledAddr) {
    Wire.end();
    if (Serial) Serial.println();
    Serial.println("3) Drawing a test picture on the OLED");
    // re-start the bus the right way round, or swapped if that's what worked
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.beginTransmission(oledAddr);
    if (Wire.endTransmission() != 0) { Wire.end(); Wire.begin(SCL_PIN, SDA_PIN); }
    oledOk = display.begin(SSD1306_SWITCHCAPVCC, oledAddr);
    if (oledOk) {
      display.clearDisplay();
      display.drawRect(0, 0, 128, 64, SSD1306_WHITE);
      display.setTextColor(SSD1306_WHITE);
      display.setTextSize(2);
      display.setCursor(16, 8);
      display.print("OLED OK");
      display.setTextSize(1);
      display.setCursor(6, 34);
      display.print("Touch the plates...");
      display.display();
      Serial.println("  Test picture sent. You should see a frame and 'OLED OK'.");
      Serial.println("  If the screen stays black now, the OLED itself may be broken.");
    } else {
      Serial.println("  OLED answered but would not start (out of memory?).");
    }
  }
  Serial.println();

  // ---- 4. Touch pad ----
  Serial.println("4) Touch pad (live, below)");
  Serial.println("  Not touching: the plate's pin should read high, roughly 2500-4095 (pulled up by 10 MOhm).");
  Serial.println("  Hold the RED plate, tap the BLACK plate: that number should drop.");
  Serial.println("  A pin with nothing on it jumps around randomly.");
  line();
  for (int i = 0; i < 2; i++) pinMode(PAD_PINS[i], INPUT);
  analogReadResolution(12);

  // measure the "not touched" value (DON'T touch the plates now)
  Serial.println("  Measuring 'not touched' values - don't touch the plates...");
  for (int i = 0; i < 2; i++) {
    long sum = 0;
    for (int k = 0; k < 64; k++) { sum += readPin(PAD_PINS[i]); delay(5); }
    baseline[i] = sum / 64;
    Serial.printf("  %s not touched = %ld\n", PAD_NAMES[i], baseline[i]);
  }
  line();
}

long readPin(int pin) {
  long sum = 0;
  for (int s = 0; s < 16; s++) sum += analogRead(pin);
  return sum / 16;
}

// Touch = the reading drops clearly below the "not touched" value.
const int DROP_PERCENT = 4;   // lower this if touches are missed
const int MIN_DROP     = 60;

void loop() {
  long v[2];
  for (int i = 0; i < 2; i++) {
    v[i] = readPin(PAD_PINS[i]);
    long need = max((long)MIN_DROP, baseline[i] * DROP_PERCENT / 100);
    long drop = baseline[i] - v[i];
    if (!touched[i] && drop > need)          touched[i] = true;
    else if (touched[i] && drop < need / 2)  touched[i] = false;
  }

  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 300) {
    lastPrint = millis();
    Serial.printf("D0: %-5s (%4ld)   D2: %-5s (%4ld)\n",
                  touched[0] ? "TRUE" : "FALSE", v[0],
                  touched[1] ? "TRUE" : "FALSE", v[1]);
  }

  if (oledOk) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    for (int i = 0; i < 2; i++) {
      display.setCursor(4, 4 + i * 24);
      display.print(PAD_NAMES[i]);
      display.print(" ");
      display.print(touched[i] ? "TRUE" : "FALSE");
    }
    display.setTextSize(1);
    display.setCursor(4, 54);
    display.printf("D0:%4ld   D2:%4ld", v[0], v[1]);
    display.display();
  }
  delay(30);
}
