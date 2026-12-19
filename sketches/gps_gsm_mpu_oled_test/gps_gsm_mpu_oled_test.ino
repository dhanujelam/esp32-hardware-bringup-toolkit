// Credentials removed for public repo; see README / *.example.h

/*
  Smart Accident Detection System - Hardware Test Sketch
  ---------------------------------------------------------
  Tests each module individually so wiring can be verified
  before writing full accident-detection logic.

  Required libraries (install via Library Manager):
    - Adafruit MPU6050
    - Adafruit Unified Sensor
    - Adafruit SSD1306
    - Adafruit GFX Library
    - TinyGPSPlus

  Wiring reference (per your breadboard):
    MPU6050  : SDA=G21, SCL=G22, VCC=3V3, GND=GND
    OLED     : SDA=G21, SCL=G22, VDD=3V3, GND=GND   (shared I2C bus)
    GPS      : TXD->G16 (ESP32 RX2), RXD->G17 (ESP32 TX2), VCC=3V3, GND=GND
    SIM800L  : TX->G26 (ESP32 RX1), RX->G27 (ESP32 TX1, via divider)
               VCC = boost converter OUT+ set to 4.0V, GND = common rail
    Buzzer   : Lead1=G13, Lead2=GND
*/

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <TinyGPSPlus.h>
#include <HardwareSerial.h>

// ---------- Pin definitions ----------
#define I2C_SDA      21
#define I2C_SCL      22

#define GPS_RX_PIN   16   // ESP32 RX2 <- GPS TXD
#define GPS_TX_PIN   17   // ESP32 TX2 -> GPS RXD

#define SIM_RX_PIN   26   // ESP32 RX1 <- SIM800L TX
#define SIM_TX_PIN   27   // ESP32 TX1 -> SIM800L RX (via divider)

#define BUZZER_PIN   13

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR    0x3C

// ---------- Objects ----------
Adafruit_MPU6050 mpu;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
TinyGPSPlus gps;
HardwareSerial gpsSerial(2);   // UART2 for GPS
HardwareSerial simSerial(1);   // UART1 for SIM800L

bool mpuOK = false;
bool oledOK = false;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n=== Smart Accident Detection System - Hardware Test ===");

  Wire.begin(I2C_SDA, I2C_SCL);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // ---------- OLED init ----------
  Serial.print("Initializing OLED... ");
  if (display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    oledOK = true;
    Serial.println("OK");
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("System Test Boot");
    display.display();
  } else {
    Serial.println("FAILED - check SDA/SCL wiring or address (0x3C/0x3D)");
  }

  // ---------- MPU6050 init ----------
  Serial.print("Initializing MPU6050... ");
  if (mpu.begin()) {
    mpuOK = true;
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    Serial.println("OK");
  } else {
    Serial.println("FAILED - check SDA/SCL wiring or I2C address (0x68)");
  }

  // ---------- GPS init ----------
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  Serial.println("GPS serial started on UART2 (9600 baud). Waiting for NMEA data...");

  // ---------- SIM800L init ----------
  simSerial.begin(9600, SERIAL_8N1, SIM_RX_PIN, SIM_TX_PIN);
  Serial.println("SIM800L serial started on UART1 (9600 baud). Sending AT test...");
  delay(2000);
  simSerial.println("AT");

  // ---------- Buzzer test ----------
  Serial.println("Testing buzzer (3 short beeps)...");
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(150);
    digitalWrite(BUZZER_PIN, LOW);
    delay(150);
  }

  Serial.println("=== Setup complete. Entering test loop ===\n");
}

unsigned long lastMPUPrint = 0;
unsigned long lastSIMCheck = 0;

void loop() {
  // ---------- MPU6050 live readings ----------
  if (mpuOK && millis() - lastMPUPrint > 1000) {
    lastMPUPrint = millis();
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    Serial.print("Accel (m/s^2) X:"); Serial.print(a.acceleration.x);
    Serial.print(" Y:"); Serial.print(a.acceleration.y);
    Serial.print(" Z:"); Serial.print(a.acceleration.z);
    Serial.print(" | Gyro (rad/s) X:"); Serial.print(g.gyro.x);
    Serial.print(" Y:"); Serial.print(g.gyro.y);
    Serial.print(" Z:"); Serial.println(g.gyro.z);

    if (oledOK) {
      display.clearDisplay();
      display.setCursor(0, 0);
      display.println("MPU6050 Live");
      display.print("AX:"); display.println(a.acceleration.x, 1);
      display.print("AY:"); display.println(a.acceleration.y, 1);
      display.print("AZ:"); display.println(a.acceleration.z, 1);
      display.display();
    }
  }

  // ---------- GPS feed ----------
  while (gpsSerial.available() > 0) {
    if (gps.encode(gpsSerial.read())) {
      if (gps.location.isValid()) {
        Serial.print("GPS Lat: "); Serial.print(gps.location.lat(), 6);
        Serial.print(" Lng: "); Serial.print(gps.location.lng(), 6);
        Serial.print(" Sats: "); Serial.println(gps.satellites.value());
      } else {
        Serial.println("GPS: waiting for fix (no satellites locked yet)...");
      }
    }
  }

  // ---------- SIM800L response check ----------
  if (millis() - lastSIMCheck > 5000) {
    lastSIMCheck = millis();
    simSerial.println("AT");
    Serial.println("SIM800L: sent AT, expecting 'OK' below if wired correctly:");
  }
  while (simSerial.available()) {
    String resp = simSerial.readString();
    Serial.print("SIM800L says: ");
    Serial.println(resp);
  }
}
