// Credentials removed for public repo; see README / *.example.h

/*
  MPU6050 TEST ONLY
  LIBRARIES TO INSTALL:
    - Adafruit MPU6050          (Adafruit)
    - Adafruit Unified Sensor   (Adafruit)
    - Adafruit BusIO            (installs automatically as a dependency)

  WIRING:
    MPU6050 VCC -> ESP32 3.3V
    MPU6050 GND -> ESP32 GND
    MPU6050 SDA -> ESP32 GPIO21
    MPU6050 SCL -> ESP32 GPIO22
    MPU6050 AD0 -> ESP32 GND   (sets I2C address to 0x68)
*/

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== MPU6050 TEST ===");

  Wire.begin(21, 22); // SDA, SCL

  if (!mpu.begin()) {
    Serial.println("[FAIL] MPU6050 not found. Check wiring/address (0x68 or 0x69).");
    while (true) delay(1000); // halt
  }
  Serial.println("[OK] MPU6050 initialized");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("Reading sensor... move/tilt/shake the board to see values change.\n");
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  Serial.print("Accel (m/s^2)  X: "); Serial.print(a.acceleration.x, 2);
  Serial.print("  Y: "); Serial.print(a.acceleration.y, 2);
  Serial.print("  Z: "); Serial.print(a.acceleration.z, 2);

  Serial.print("   |   Gyro (rad/s)  X: "); Serial.print(g.gyro.x, 2);
  Serial.print("  Y: "); Serial.print(g.gyro.y, 2);
  Serial.print("  Z: "); Serial.print(g.gyro.z, 2);

  Serial.print("   |   Temp: "); Serial.print(temp.temperature, 1); Serial.println(" C");

  delay(200);
}
