// Credentials removed for public repo; see README / *.example.h

// Run this on BOTH the Remote and the Bot, one at a time.
// Note down each MAC address â you'll paste them into the ESP-NOW sketches.

#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  Serial.println();
  Serial.print("This board's MAC address: ");
  Serial.println(WiFi.macAddress());
}

void loop() {}
