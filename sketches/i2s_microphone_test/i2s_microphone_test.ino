// Credentials removed for public repo; see README / *.example.h

#include <driver/i2s.h>

#define I2S_WS    15   // Word Select (LRCLK)
#define I2S_SCK   14   // Bit Clock (BCLK)
#define I2S_SD    32   // Serial Data (DOUT from mic)

#define I2S_PORT      I2S_NUM_0
#define SAMPLE_RATE   16000
#define BUFFER_LEN    512

int32_t i2sBuffer[BUFFER_LEN];

void setupI2S() {
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = BUFFER_LEN,
    .use_apll = false
  };

  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_SCK,
    .ws_io_num = I2S_WS,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = I2S_SD
  };

  esp_err_t err = i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);
  if (err != ESP_OK) {
    Serial.printf("ERROR: i2s_driver_install failed: %d\n", err);
  }
  err = i2s_set_pin(I2S_PORT, &pin_config);
  if (err != ESP_OK) {
    Serial.printf("ERROR: i2s_set_pin failed: %d\n", err);
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("=== INMP441 mic test starting ===");

  setupI2S();
  Serial.println("I2S initialized. Talk near the mic and watch the peak values.");
}

void loop() {
  size_t bytesRead = 0;
  i2s_read(I2S_PORT, (void*)i2sBuffer, sizeof(i2sBuffer), &bytesRead, portMAX_DELAY);
  int samplesRead = bytesRead / sizeof(int32_t);

  int32_t maxVal = 0;
  int64_t sumVal = 0;

  for (int i = 0; i < samplesRead; i++) {
    int32_t sample = i2sBuffer[i] >> 14;
    int32_t absSample = abs(sample);
    if (absSample > maxVal) maxVal = absSample;
    sumVal += absSample;
  }

  int32_t avgVal = samplesRead > 0 ? (sumVal / samplesRead) : 0;

  Serial.print("peak:");
  Serial.print(maxVal);
  Serial.print("\tavg:");
  Serial.println(avgVal);

  delay(50);
}
