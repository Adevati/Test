#include "sensor.h"

#include <Arduino.h>
#include <esp_timer.h>

#include "config.h"
#include "core.h"
#include "tfluna.h"

namespace {

TfParser parser;
GateDetector detector;
QueueHandle_t breaks = nullptr;
volatile uint16_t wantRange = LIDAR_DEFAULT_RANGE_CM;
volatile uint16_t curRange = LIDAR_DEFAULT_RANGE_CM;
volatile bool isBlocked = false;
volatile uint16_t lastDist = 0;
volatile uint16_t lastAmp = 0;
volatile int64_t lastFrameUs = -10000000;

void sensorTask(void*) {
  for (;;) {
    if (wantRange != curRange) {
      detector.setRange(wantRange);
      curRange = wantRange;
    }
    int n = Serial2.available();
    const int64_t t = esp_timer_get_time();
    while (n-- > 0) {
      const int b = Serial2.read();
      if (b < 0) break;
      TfFrame f;
      if (!parser.push((uint8_t)b, &f)) continue;
      const int64_t frameUs = frameEndUs(t, n, LIDAR_FRAME_RATE_HZ);
      int64_t breakUs;
      if (detector.addSample(frameUs, f.dist, f.amp, &breakUs)) xQueueSend(breaks, &breakUs, 0);
      isBlocked = detector.blocked();
      lastDist = detector.lastValidDist();
      lastAmp = f.amp;
      lastFrameUs = t;
    }
    vTaskDelay(1);  // 1 ms: frames arrive every 4 ms
  }
}

}  // namespace

void sensor::begin(uint16_t rangeCm) {
  breaks = xQueueCreate(16, sizeof(int64_t));
  wantRange = rangeCm;
  curRange = rangeCm;
  detector.configure(rangeCm, LIDAR_MIN_AMP, LIDAR_BLOCK_FRAMES, LIDAR_CLEAR_FRAMES,
                     LIDAR_LATENCY_US);

  Serial2.setRxBufferSize(1024);
  Serial2.begin(115200, SERIAL_8N1, PIN_LIDAR_RX, PIN_LIDAR_TX);
  delay(400);  // TF-Luna boot time
  uint8_t cmd[8];
  const size_t len = tfCmdSetFrameRate(cmd, LIDAR_FRAME_RATE_HZ);
  Serial2.write(cmd, len);

  // Higher priority than loop() (1), on the same core as loop(): Wi-Fi runs on core 0.
  xTaskCreatePinnedToCore(sensorTask, "lidar", 4096, nullptr, 5, nullptr, 1);
}

void sensor::setRange(uint16_t cm) {
  if (cm < LIDAR_MIN_RANGE_CM) cm = LIDAR_MIN_RANGE_CM;
  if (cm > LIDAR_MAX_RANGE_CM) cm = LIDAR_MAX_RANGE_CM;
  wantRange = cm;
}

uint16_t sensor::range() { return wantRange; }

bool sensor::popBreak(int64_t* tUs) {
  return breaks != nullptr && xQueueReceive(breaks, tUs, 0) == pdTRUE;
}

bool sensor::blocked() { return isBlocked; }
uint16_t sensor::distCm() { return lastDist; }
uint16_t sensor::amp() { return lastAmp; }
bool sensor::lidarOk() { return esp_timer_get_time() - lastFrameUs < 500000; }
