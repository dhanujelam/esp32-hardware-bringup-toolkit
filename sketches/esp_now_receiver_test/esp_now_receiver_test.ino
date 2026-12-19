// Credentials removed for public repo; see README / *.example.h

#include <WiFi.h>
#include <esp_now.h>

// =====================================================
// DATA STRUCTURE
// MUST MATCH THE ESP32 SENDER
// =====================================================

typedef struct {

  bool motorOn;

  uint16_t pwm;

  uint8_t speedPercent;

} MotorData;


// Received data
MotorData receivedData;


// =====================================================
// ESP-NOW RECEIVE CALLBACK
// =====================================================

void onDataRecv(
  const uint8_t *mac,
  const uint8_t *incomingData,
  int len
) {

  // Make sure the packet is the expected size
  if (len != sizeof(MotorData)) {
    Serial.print("Wrong packet size: ");
    Serial.println(len);
    return;
  }


  // Copy received packet
  memcpy(
    &receivedData,
    incomingData,
    sizeof(receivedData)
  );


  // ---------------------------------------------------
  // DISPLAY RECEIVED DATA
  // ---------------------------------------------------

  Serial.println();
  Serial.println("========== ESP-NOW DATA ==========");

  Serial.print("Motor: ");

  if (receivedData.motorOn) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }


  Serial.print("PWM: ");
  Serial.print(receivedData.pwm);
  Serial.println("/1023");


  Serial.print("Speed: ");
  Serial.print(receivedData.speedPercent);
  Serial.println("%");


  Serial.println("==================================");
}


// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);

  delay(500);


  Serial.println();
  Serial.println("==================================");
  Serial.println(" ESP32-S3 ESP-NOW RECEIVER");
  Serial.println("==================================");


  // ---------------------------------------------------
  // WIFI MODE
  // ---------------------------------------------------

  WiFi.mode(WIFI_STA);

  WiFi.disconnect();


  // ---------------------------------------------------
  // PRINT S3 MAC
  // ---------------------------------------------------

  Serial.println();

  Serial.print("S3 MAC Address: ");
  Serial.println(WiFi.macAddress());


  // ---------------------------------------------------
  // ESP-NOW INITIALIZATION
  // ---------------------------------------------------

  if (esp_now_init() != ESP_OK) {

    Serial.println();
    Serial.println("ESP-NOW INIT FAILED!");

    return;
  }


  // ---------------------------------------------------
  // REGISTER RECEIVE CALLBACK
  // ---------------------------------------------------

  esp_now_register_recv_cb(onDataRecv);


  Serial.println();
  Serial.println("ESP-NOW RECEIVER READY");
  Serial.println("Waiting for motor ESP32...");
  Serial.println();
}


// =====================================================
// LOOP
// =====================================================

void loop() {

  // Nothing needed here.

  // ESP-NOW reception happens through
  // the callback above.

  delay(10);
}
