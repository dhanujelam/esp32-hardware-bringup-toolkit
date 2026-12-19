// Credentials removed for public repo; see README / *.example.h

/*
  MPU6050 + OLED TEST
  (Using classic MPU6050.h / I2Cdevlib library)

  LIBRARIES TO INSTALL:
    - Adafruit GFX Library     (Adafruit)
    - Adafruit SSD1306         (Adafruit)
    - MPU6050                  (by Electronic Cats / I2Cdevlib)

  WIRING:
    OLED VCC    -> ESP32 3.3V
    OLED GND    -> ESP32 GND
    OLED SDA    -> ESP32 GPIO21
    OLED SCL    -> ESP32 GPIO22

    MPU6050 VCC -> ESP32 3.3V
    MPU6050 GND -> ESP32 GND
    MPU6050 SDA -> ESP32 GPIO21   (shared bus)
    MPU6050 SCL -> ESP32 GPIO22   (shared bus)
    MPU6050 AD0 -> ESP32 GND      (address 0x68)
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MPU6050.h>

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDR     0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
MPU6050 mpu;

bool oledOK = false;
bool mpuOK  = false;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== MPU6050 + OLED TEST ===");

  Wire.begin(21, 22); // SDA, SCL

  // ---- OLED ----
  oledOK = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  Serial.println(oledOK ? "[OK] OLED initialized" : "[FAIL] OLED not found at 0x3C");

  if (oledOK) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("Booting...");
    display.display();
  }

  // ---- MPU6050 ----
  mpu.initialize();
  mpuOK = mpu.testConnection();
  Serial.println(mpuOK ? "[OK] MPU6050 connected" : "[FAIL] MPU6050 not detected");

  if (oledOK) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("OLED: OK");
    display.setCursor(0, 10);
    display.print("MPU: ");
    display.println(mpuOK ? "OK" : "FAIL");
    display.display();
    delay(1500);
  }

  Serial.println("Move/tilt/shake the board to see values change.\n");
}

void loop() {
  int16_t ax, ay, az, gx, gy, gz;

  if (mpuOK) {
    mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  } else {
    ax = ay = az = gx = gy = gz = 0;
  }

  // ---- Serial output ----
  Serial.print("AX="); Serial.print(ax);
  Serial.print(" AY="); Serial.print(ay);
  Serial.print(" AZ="); Serial.print(az);
  Serial.print("  GX="); Serial.print(gx);
  Serial.print(" GY="); Serial.print(gy);
  Serial.print(" GZ="); Serial.println(gz);

  // ---- OLED output ----
  if (oledOK) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);

    display.print("MPU: ");
    display.println(mpuOK ? "OK" : "FAIL");

    display.println("Accel (raw)");
    display.print("X:"); display.print(ax);
    display.print(" Y:"); display.println(ay);
    display.print("Z:"); display.println(az);

    display.println("Gyro (raw)");
    display.print("X:"); display.print(gx);
    display.print(" Y:"); display.println(gy);

    display.display();
  }

  delay(300);
}
