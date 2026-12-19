# ESP32 Hardware Bring-Up & Diagnostic Toolkit

![Platform](https://img.shields.io/badge/Platform-ESP32%20%2F%20ESP32--S3-blue)
![Use](https://img.shields.io/badge/Purpose-Bench%20Diagnostics%20%26%20Bring--Up-green)
![License](https://img.shields.io/badge/License-MIT-lightgrey)

Standalone, zero-dependency diagnostic sketches recovered from real ESP32 / ESP32-S3 robotics, safety, and Edge-AI prototyping sessions — designed to isolate wiring issues before integrating full firmware.

---

## Diagnostic Sketches

| Sketch | Hardware / Protocol | What It Checks |
|---|---|---|
| [`sketches/i2c_scanner/`](sketches/i2c_scanner/) | I2C (`SDA 21 / SCL 22`) | Probes addresses `0x01–0x7E` to verify MPU6050 (`0x68`), ADXL345 (`0x53`/`0x1D`), OLED (`0x3C`), VL53L0X (`0x29`) |
| [`sketches/get_mac_address/`](sketches/get_mac_address/) | ESP-NOW / Wi-Fi STA | Prints board MAC address for pairing ESP-NOW nodes |
| [`sketches/esp_now_receiver_test/`](sketches/esp_now_receiver_test/) | ESP-NOW | Minimal receiver callback printing struct payloads and board MAC |
| [`sketches/mpu6050_test/`](sketches/mpu6050_test/) | MPU6050 (I2C) | Raw accelerometer/gyroscope verification |
| [`sketches/mpu6050_oled_test/`](sketches/mpu6050_oled_test/) | MPU6050 + SSD1306 | Combined I2C bus sharing + live OLED printout |
| [`sketches/st7735_pinout_test/`](sketches/st7735_pinout_test/) | ST7735 TFT + ADXL345 + HC-SR04 | Full pinout verification with `Adafruit_ST7735` tab cycling |
| [`sketches/i2s_microphone_test/`](sketches/i2s_microphone_test/) | I2S Mic (`WS 15, SCK 14, SD 32`) | 16 kHz / 512-sample I2S audio capture sanity check |
| [`sketches/gps_gsm_mpu_oled_test/`](sketches/gps_gsm_mpu_oled_test/) | MPU6050 + NEO-6M + SIM800L + OLED + Buzzer | Bench bring-up for vehicle accident detection boards (`RX2 16/TX2 17`, `RX1 26/TX1 27`, `BUZZER 13`) |

## License
MIT License — see [LICENSE](LICENSE).
