// Credentials removed for public repo; see README / *.example.h

/*
  I2C SCANNER - run this alone, ignore the rest of the project for now.
  Confirms whether ANYTHING responds on the I2C bus, independent of the
  ADXL345 library. If this finds nothing, it's a wiring/power problem,
  not a code problem.

  Expected: ADXL345 should show up at address 0x53 (or 0x1D if SDO/ALT
  is tied to VCC instead of GND).
*/

#include <Wire.h>

void setup() {
  Wire.begin(21, 22); // SDA=21, SCL=22
  Serial.begin(115200);
  delay(500);
  Serial.println("I2C Scanner starting...");
}

void loop() {
  int found = 0;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    byte error = Wire.endTransmission();
    if (error == 0) {
      Serial.print("Device found at address 0x");
      if (addr < 16) Serial.print("0");
      Serial.println(addr, HEX);
      found++;
    }
  }
  if (found == 0) {
    Serial.println("No I2C devices found - check wiring/power.");
  }
  Serial.println("---");
  delay(3000);
}
