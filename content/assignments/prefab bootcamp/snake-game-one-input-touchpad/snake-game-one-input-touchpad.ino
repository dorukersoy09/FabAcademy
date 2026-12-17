/*
  Doruk Ersoy - Fab Bootcamp board: ONE-PAD SNAKE
  Seeed Studio XIAO ESP32C6 + 0.96" SSD1306 OLED (I2C) + 2 copper plates

  ---------------------------------------------------------------
  HOW TO PLAY
  ---------------------------------------------------------------
    Every tap  -> snake turns LEFT
    Game over  -> tap to play again
  A "touch" means your finger (or two fingers) touches BOTH plates at once.

  ---------------------------------------------------------------
  HOW THE PAD WORKS
  ---------------------------------------------------------------
        3V3 ---[ 10 MOhm ]---+--- D2 (GPIO2, analog pin)
                            |
                      BLACK plate          RED plate --- GND

  Nothing touched: the 10 MOhm pulls D2 up to 3.3 V (reads high, near 4095).
  Finger bridges both plates: your skin connects D2 to GND a little,
  so the voltage drops. The sketch measures the "not touched" value at
  start-up (DON'T touch the plates for the first 2 seconds) and counts a
  clear drop below it as a touch.

  ---------------------------------------------------------------
  WIRING
  ---------------------------------------------------------------
    What            XIAO pin   ESP32-C6 GPIO
    BLACK plate     D2 or D0             wire straight to the pin (sketch finds which)
    10 MOhm          pin -> 3V3           one leg on that pin, other leg on 3V3
    RED plate       GND                  (you already did this)
    (no LED on D0 any more, so the plate can use D0)
    LED 2           D1         GPIO1     flashes on food, stays on at game over
    OLED            GND->GND, VCC->3V3, SDA->D4 (GPIO22), SCL->D5 (GPIO23)

  ---------------------------------------------------------------
  ARDUINO IDE SETTINGS
  ---------------------------------------------------------------
    Boards Manager:  "esp32 by Espressif Systems" version 3.x
    Board:           XIAO_ESP32C6
    USB CDC On Boot: Enabled
    Libraries:       "Adafruit SSD1306" and "Adafruit GFX Library"
    Serial Monitor:  115200 baud -> shows the pad reading for tuning
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#if !defined(ARDUINO_ARCH_ESP32)
#error "Select Tools > Board > esp32 > XIAO_ESP32C6 (install 'esp32 by Espressif Systems' 3.x)"
#endif

// ---------------- Pins (raw GPIO numbers) ----------------
// Touch plates on D0 and D2 (both watched, either one counts as a tap)
const int PAD_PINS[2] = { 0, 2 };          // D0, D2
const char* PAD_NAMES[2] = { "D0", "D2" };
const int SDA_PIN  = 22;   // D4
const int SCL_PIN  = 23;   // D5

// ---------------- Touch detection (same logic as the board test) ----------------
// At start-up the sketch measures each pin's "not touched" value (baseline).
// A touch = the reading drops clearly below that baseline. No fixed numbers.
const int DROP_PERCENT = 4;    // lower this if touches are missed, raise if it turns by itself
const int MIN_DROP     = 60;
const int SAMPLES      = 16;   // analog readings averaged each time
const bool PRINT_READINGS = true;

long baseline[2] = { 4095, 4095 };
long reading[2]  = { 4095, 4095 };
bool padTouched[2] = { false, false };
bool touched = false;          // true while either plate is touched

// ---------------- Display ----------------
const int SCREEN_W = 128, SCREEN_H = 64;
Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, -1);
bool displayOk = false;

// ---------------- Game ----------------
// Directions in clockwise order, so "turn right" is just +1.
enum { UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3 };

const int CELL   = 4;
const int TOP    = 8;
const int GRID_W = SCREEN_W / CELL;          // 32
const int GRID_H = (SCREEN_H - TOP) / CELL;  // 14
const int MAX_LEN = GRID_W * GRID_H;

int8_t snakeX[MAX_LEN];
int8_t snakeY[MAX_LEN];
int snakeLen;
int dir;
int foodX, foodY;
int score = 0, best = 0;
bool gameOver = false;
unsigned long lastStep = 0;
const unsigned long START_STEP_MS = 200;     // smaller = faster snake
unsigned long stepMs = START_STEP_MS;
unsigned long gameOverAt = 0;               // ignore restarts for a moment after crashing

// Turns waiting for the next step (so two quick taps = U-turn)
const int QUEUE_MAX = 3;
int turnQueue[QUEUE_MAX];
int queueLen = 0;

// =========================================================================
// Touch sensing
// =========================================================================

long readPin(int pin) {
  long total = 0;
  for (int i = 0; i < SAMPLES; i++) total += analogRead(pin);
  return total / SAMPLES;
}

void calibrateTouch() {
  Serial.println("Calibrating - don't touch the plates...");
  for (int i = 0; i < 2; i++) {
    pinMode(PAD_PINS[i], INPUT);
    long sum = 0;
    for (int k = 0; k < 64; k++) { sum += readPin(PAD_PINS[i]); delay(5); }
    baseline[i] = sum / 64;
    Serial.printf("  %s not touched = %ld\n", PAD_NAMES[i], baseline[i]);
  }
}

// Board-test logic: TRUE when the reading drops clearly below the baseline,
// back to FALSE when it has mostly recovered.
bool updateTouch() {
  for (int i = 0; i < 2; i++) {
    reading[i] = readPin(PAD_PINS[i]);
    long need = max((long)MIN_DROP, baseline[i] * DROP_PERCENT / 100);
    long drop = baseline[i] - reading[i];
    if (!padTouched[i] && drop > need)          padTouched[i] = true;
    else if (padTouched[i] && drop < need / 2)  padTouched[i] = false;
  }
  touched = padTouched[0] || padTouched[1];
  return touched;
}

void printReadings() {
  static unsigned long lastPrint = 0;
  if (!PRINT_READINGS || millis() - lastPrint < 300) return;
  lastPrint = millis();
  if (!Serial) return;              // nobody listening: don't waste time
  Serial.printf("D0: %-5s (%4ld)   D2: %-5s (%4ld)\n",
                padTouched[0] ? "TRUE" : "FALSE", reading[0],
                padTouched[1] ? "TRUE" : "FALSE", reading[1]);
}

// =========================================================================
// Game
// =========================================================================

bool onSnake(int x, int y) {
  for (int i = 0; i < snakeLen; i++)
    if (snakeX[i] == x && snakeY[i] == y) return true;
  return false;
}

void placeFood() {
  do {
    foodX = random(GRID_W);
    foodY = random(GRID_H);
  } while (onSnake(foodX, foodY));
}

void newGame() {
  snakeLen = 3;
  for (int i = 0; i < snakeLen; i++) {
    snakeX[i] = GRID_W / 2 - i;
    snakeY[i] = GRID_H / 2;
  }
  dir = RIGHT;
  queueLen = 0;
  score = 0;
  stepMs = START_STEP_MS;
  gameOver = false;
  placeFood();
  lastStep = millis();
  Serial.println("New game!");
}

void queueTurn(int amount) {           // -1 = left
  if (queueLen < QUEUE_MAX) turnQueue[queueLen++] = amount;
  Serial.println("Turn LEFT");
}

// Every new touch (FALSE -> TRUE) = one LEFT turn.
void handleInput(bool nowTouched) {
  static bool wasTouched = false;
  bool newTap = nowTouched && !wasTouched;
  wasTouched = nowTouched;
  if (!newTap) return;

  if (!gameOver) {
    queueTurn(-1);
  } else if (millis() - gameOverAt > 600) {
    // short pause so the finger that crashed the snake doesn't restart it
    newGame();
  }
}

void stepGame() {
  if (queueLen > 0) {
    dir = (dir + turnQueue[0] + 4) % 4;
    for (int i = 1; i < queueLen; i++) turnQueue[i - 1] = turnQueue[i];
    queueLen--;
  }

  int nx = snakeX[0], ny = snakeY[0];
  if (dir == UP)    ny--;
  if (dir == DOWN)  ny++;
  if (dir == LEFT)  nx--;
  if (dir == RIGHT) nx++;

  bool hit = (nx < 0 || nx >= GRID_W || ny < 0 || ny >= GRID_H);
  bool eating = (!hit && nx == foodX && ny == foodY);
  int checkLen = eating ? snakeLen : snakeLen - 1;   // tail moves away unless eating
  for (int i = 0; i < checkLen && !hit; i++)
    if (snakeX[i] == nx && snakeY[i] == ny) hit = true;

  if (hit) {
    gameOver = true;
    gameOverAt = millis();
    if (score > best) best = score;
    Serial.print("Game over! Score: "); Serial.println(score);
    return;
  }

  if (eating && snakeLen < MAX_LEN) snakeLen++;
  for (int i = snakeLen - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }
  snakeX[0] = nx;
  snakeY[0] = ny;

  if (eating) {
    score++;
    if (stepMs > 90) stepMs -= 8;
    if (snakeLen < MAX_LEN) placeFood();
  }
}

void drawGame() {
  if (!displayOk) return;
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(score);
  // live pad numbers, same as the board test (* = TRUE)
  display.setCursor(24, 0);
  display.printf("D0:%4ld%c D2:%4ld%c", reading[0], padTouched[0] ? '*' : ' ',
                 reading[1], padTouched[1] ? '*' : ' ');
  display.drawFastHLine(0, TOP - 1, SCREEN_W, SSD1306_WHITE);

  display.drawRect(foodX * CELL, TOP + foodY * CELL, CELL, CELL, SSD1306_WHITE);
  for (int i = 0; i < snakeLen; i++) {
    int px = snakeX[i] * CELL, py = TOP + snakeY[i] * CELL;
    if (i == 0) display.fillRect(px, py, CELL, CELL, SSD1306_WHITE);
    else        display.fillRect(px, py, CELL - 1, CELL - 1, SSD1306_WHITE);
  }

  if (gameOver) {
    display.fillRect(14, 22, 100, 36, SSD1306_BLACK);
    display.drawRect(14, 22, 100, 36, SSD1306_WHITE);
    display.setCursor(37, 27); display.print("GAME OVER");
    display.setCursor(34, 37); display.print("Score: "); display.print(score);
    display.setCursor(26, 47); display.print("Tap to play");
  }
  display.display();
}

void showSplash() {
  if (!displayOk) return;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(16, 4);
  display.print("SNAKE");
  display.setTextSize(1);
  display.setCursor(4, 30); display.print("Tap = turn left");
  display.setCursor(4, 52); display.print("Don't touch yet...");
  display.display();
}

// =========================================================================

void setup() {
  // ---- same start-up as the board test ----
  Serial.begin(115200);
#if ARDUINO_USB_CDC_ON_BOOT
  Serial.setTxTimeoutMs(0);
#endif
  unsigned long start = millis();
  while (!Serial && millis() - start < 4000) delay(10);
  delay(500);
  Serial.println();
  Serial.println("=== Doruk's one-pad snake ===");

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);
  displayOk = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (!displayOk) Serial.println("OLED not found at 0x3C! Check the wires (or try 0x3D).");
  showSplash();

  // ---- touch pad: exactly the board test's steps ----
  for (int i = 0; i < 2; i++) pinMode(PAD_PINS[i], INPUT);
  analogReadResolution(12);
  calibrateTouch();

  randomSeed(esp_random());
  newGame();
  drawGame();
}

void loop() {
  // ---- touch pad: exactly the board test's loop ----
  bool t = updateTouch();
  printReadings();

  // ---- game ----
  handleInput(t);
  if (!gameOver && millis() - lastStep >= stepMs) {
    lastStep = millis();
    stepGame();
  }
  drawGame();      // redraw every loop, like the board test
  delay(30);       // same pace as the board test
}
