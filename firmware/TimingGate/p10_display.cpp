#include "config.h"
#if BUILD_DISPLAY_UNIT

#include "p10_display.h"

#include <SPI.h>
#include <esp_arduino_version.h>
#include <string.h>

#include "pins.h"

namespace {
constexpr uint32_t kOePwmHz = 20000;
constexpr uint8_t kOePwmBits = 8;
#if ESP_ARDUINO_VERSION_MAJOR < 3
constexpr uint8_t kOeLedcChannel = 0;
#endif
}  // namespace

void P10Display::begin() {
  pinMode(PIN_P10_LAT, OUTPUT);
  pinMode(PIN_P10_A, OUTPUT);
  pinMode(PIN_P10_B, OUTPUT);
  digitalWrite(PIN_P10_LAT, LOW);

#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_P10_OE, kOePwmHz, kOePwmBits);
#else
  ledcSetup(kOeLedcChannel, kOePwmHz, kOePwmBits);
  ledcAttachPin(PIN_P10_OE, kOeLedcChannel);
#endif
  oeWrite(0);

  SPI.begin(PIN_P10_CLK, -1, PIN_P10_DATA, -1);

  FrameBuffer blank;
  show(blank);
  xTaskCreatePinnedToCore(taskEntry, "p10", 3072, this, 5, nullptr, 1);
}

void P10Display::oeWrite(uint8_t duty) {
  const uint32_t d = PANEL_OE_ACTIVE_HIGH ? duty : (uint32_t)(255 - duty);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PIN_P10_OE, d);
#else
  ledcWrite(kOeLedcChannel, d);
#endif
}

void P10Display::setBrightness(uint8_t pct) {
  userPct_ = pct < 1 ? 1 : (pct > 100 ? 100 : pct);
  recomputeDuty();
}

void P10Display::recomputeDuty() {
  uint32_t duty = (uint32_t)userPct_ * 255 / 100;
  if (lit_ > 0) {
    const float fullMa = lit_ * PANEL_MA_PER_PIXEL;  // current at 100 % duty
    const float maxDuty = (float)POWER_BUDGET_MA / fullMa * 255.0f;
    if (maxDuty < (float)duty) duty = (uint32_t)maxDuty;
    estMa_ = (uint32_t)(fullMa * duty / 255.0f);
  } else {
    estMa_ = 0;
  }
  duty_ = (uint8_t)(duty > 255 ? 255 : duty);
}

void P10Display::show(const FrameBuffer& fb) {
  uint8_t tmp[4][kP10ScanBytes];
  p10BuildScan(fb, tmp, PANEL_SWAP_ORDER, PANEL_DATA_ACTIVE_LOW);
  portENTER_CRITICAL(&mux_);
  memcpy(next_, tmp, sizeof(tmp));
  dirty_ = true;
  portEXIT_CRITICAL(&mux_);
  lit_ = fb.litCount();
  recomputeDuty();
}

void P10Display::taskEntry(void* arg) {
  P10Display* self = static_cast<P10Display*>(arg);
  TickType_t last = xTaskGetTickCount();
  for (;;) {
    self->scanRow();
    vTaskDelayUntil(&last, 1);  // 1 ms per scan row -> 250 Hz refresh
  }
}

void P10Display::scanRow() {
  if (dirty_) {
    portENTER_CRITICAL(&mux_);
    memcpy(live_, next_, sizeof(live_));
    dirty_ = false;
    portEXIT_CRITICAL(&mux_);
  }
  oeWrite(0);  // blank while shifting (the SPI transfer outlasts one PWM period)
  SPI.beginTransaction(SPISettings(PANEL_SPI_HZ, MSBFIRST, SPI_MODE0));
  SPI.writeBytes(live_[row_], kP10ScanBytes);
  SPI.endTransaction();
  digitalWrite(PIN_P10_LAT, HIGH);
  digitalWrite(PIN_P10_LAT, LOW);
  digitalWrite(PIN_P10_A, (row_ & 1) ? HIGH : LOW);
  digitalWrite(PIN_P10_B, (row_ & 2) ? HIGH : LOW);
  oeWrite(duty_);
  row_ = (row_ + 1) & 3;
}

#endif  // BUILD_DISPLAY_UNIT
