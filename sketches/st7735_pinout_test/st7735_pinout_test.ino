// Credentials removed for public repo; see README / *.example.h

/*
  FINAL PINOUT TEST CODE - Adafruit_ST7735 + all sensors/buttons
  Based on the working ST7735 test code (hardware SPI, Adafruit_GFX/Adafruit_ST7735)

  IMPORTANT: set TAB_TYPE below to whichever variant looked CORRECT
  when you ran the tab-cycling test (BLACKTAB / GREENTAB / REDTAB).
  Defaulting to BLACKTAB - change if a different one rendered properly.

  Pinout used:
    TFT_CS   = 5
    TFT_DC   = 27   <- matches your working code (moved off GPIO2, which
                        is now free since it's a boot-strapping pin)
    TFT_RST  = 4
    TFT_MOSI = 23  (hardware SPI / VSPI default - not directly used by
                     the 3-arg constructor below, but wired this way)
    TFT_SCLK = 18  (hardware SPI / VSPI default)
    TFT_BL   = tied directly to 3.3V (no GPIO needed)

    BTN_MODE  = 25  (INPUT_PULLUP, active-low)
    BTN_ESTOP = 26  (INPUT_PULLUP, active-low)

    ADXL345 SDA = 21, SCL = 22  (I2C)

    HC-SR04 TRIG = 32, ECHO = 33  (ECHO needs 1k/2k voltage divider, 5V->3.3V)
*/

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

// ---- Set this to whichever tab variant looked correct in your earlier test ----
#define TAB_TYPE INITR_BLACKTAB   // change to INITR_GREENTAB or INITR_REDTAB if needed

#define TFT_CS   5
#define TFT_DC   27
#define TFT_RST  4

#define BTN_MODE   25
#define BTN_ESTOP  26
#define TRIG_PIN   32
#define ECHO_PIN   33

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 300;

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("boot");

  pinMode(BTN_MODE, INPUT_PULLUP);
  pinMode(BTN_ESTOP, INPUT_PULLUP);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Wire.begin(21, 22); // explicit I2C pins - matches the working scanner test

  // ---- TFT init ----
  tft.initR(TAB_TYPE);
  tft.fillScreen(ST77XX_BLACK);
  tft.setRotation(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(0, 0);
  tft.println("TFT OK");
  Serial.println("TFT initialized.");

  // ---- ADXL345 init ----
  if (!accel.begin()) {
    Serial.println("ADXL345 NOT DETECTED - check wiring on SDA21/SCL22.");
    tft.setTextColor(ST77XX_RED);
    tft.println("ADXL345 FAIL");
  } else {
    accel.setRange(ADXL345_RANGE_4_G);
    Serial.println("ADXL345 detected OK.");
    tft.setTextColor(ST77XX_GREEN);
    tft.println("ADXL345 OK");
  }

  tft.setTextColor(ST77XX_WHITE);
  delay(1000);
  tft.fillScreen(ST77XX_BLACK);
}

void loop() {
  unsigned long now = millis();
  if (now - lastUpdate < UPDATE_INTERVAL) return;
  lastUpdate = now;

  // ---- Buttons ----
  bool modePressed = (digitalRead(BTN_MODE) == LOW);
  bool estopPressed = (digitalRead(BTN_ESTOP) == LOW);

  // ---- Accelerometer ----
  sensors_event_t event;
  accel.getEvent(&event);

  // ---- Ultrasonic ----
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  float distanceCm = (duration == 0) ? -1 : duration * 0.0343 / 2.0;

  // ---- Serial output ----
  Serial.print("MODE:"); Serial.print(modePressed ? "PRESSED" : "released");
  Serial.print("  ESTOP:"); Serial.print(estopPressed ? "PRESSED" : "released");
  Serial.print("  Accel X:"); Serial.print(event.acceleration.x, 2);
  Serial.print(" Y:"); Serial.print(event.acceleration.y, 2);
  Serial.print(" Z:"); Serial.print(event.acceleration.z, 2);
  Serial.print("  Dist:");
  if (distanceCm > 0) Serial.print(distanceCm, 1); else Serial.print("NA");
  Serial.println(" cm");

  // ---- TFT output ----
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(0, 0);
  tft.setTextSize(1);

  tft.setTextColor(modePressed ? ST77XX_YELLOW : ST77XX_WHITE);
  tft.print("MODE: "); tft.println(modePressed ? "PRESSED" : "up");

  tft.setTextColor(estopPressed ? ST77XX_RED : ST77XX_WHITE);
  tft.print("ESTOP: "); tft.println(estopPressed ? "PRESSED" : "up");

  tft.setTextColor(ST77XX_CYAN);
  tft.print("X:"); tft.print(event.acceleration.x, 1);
  tft.print(" Y:"); tft.print(event.acceleration.y, 1);
  tft.print(" Z:"); tft.println(event.acceleration.z, 1);

  tft.setTextColor(ST77XX_WHITE);
  tft.print("Dist: ");
  if (distanceCm > 0) { tft.print(distanceCm, 1); tft.println(" cm"); }
  else tft.println("NA");
}
