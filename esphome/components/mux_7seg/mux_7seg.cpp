#include "mux_7seg.h"
#include "esphome/core/hal.h"
#ifdef USE_OTA
#include "esphome/components/ota/ota_backend.h"
#endif

namespace esphome {
namespace mux_7seg {

static const char *const TAG = "mux_7seg";
static Mux7SegComponent *instance = nullptr;

// Segment look-up table, inverted
static const char lut[10] = {
  [0] = 0b1000000,
  [1] = 0b1111001,
  [2] = 0b0100100,
  [3] = 0b0110000,
  [4] = 0b0011001,
  [5] = 0b0010010,
  [6] = 0b0000010,
  [7] = 0b1111000,
  [8] = 0b0000000,
  [9] = 0b0010000,
};

void Mux7SegComponent::setup() {
  instance = this;

  for (int pin = 0; pin < 7; pin++)
    pcf8574_->pin_mode(pin, gpio::FLAG_OUTPUT);

#ifdef USE_OTA
  ota::get_global_ota_callback()->add_on_state_callback(
      [this](ota::OTAState state, float progress, uint8_t error, ota::OTAComponent *comp) {
        InterruptLock const lock;
        switch (state) {
        case ota::OTA_STARTED:
          ESP_LOGI(TAG, "Stopping muxing");
          timer1_disable();
          this->ota_state();
          break;
        case ota::OTA_ABORT:
        case ota::OTA_ERROR:
          ESP_LOGI(TAG, "Restarting muxing");
          timer1_enable(TIM_DIV256, TIM_EDGE, TIM_LOOP);
          break;
        default:
          // no-op
          break;
        }
      });
#endif

  InterruptLock const lock;
  timer1_attachInterrupt(Mux7SegComponent::isr);
  timer1_enable(TIM_DIV256, TIM_EDGE, TIM_LOOP);  // 80 MHz / 256 = 312.5 kHz
  timer1_write(3124);                             // 100 Hz
}

void Mux7SegComponent::update() {
  if (writer_.has_value())
    (*writer_)(*this);
}

void Mux7SegComponent::print(float f) {
  int i = (int)(f + 0.5);
  int buf = lut[(i % 10)];
  i /= 10;
  buf |= lut[(i % 10)] << 8;
  buf_ = buf;
}

void Mux7SegComponent::isr() {
  instance->mux();
}

void Mux7SegComponent::mux() {
  common_[active_common_]->digital_write(false);

  if (active_common_ == 0)
    pcf8574_->masked_write(0x7f, buf_);
  else
    pcf8574_->masked_write(0x7f, buf_ >> 8);

  active_common_ = (active_common_ + 1) % common_.size();
  common_[active_common_]->digital_write(true);
}

void Mux7SegComponent::ota_state() {
  active_common_ = 0;
  common_[active_common_]->digital_write(true);
  for (size_t i = 0; i < common_.size(); i++)
    if (i != active_common_)
      common_[i]->digital_write(false);
  pcf8574_->masked_write(0x7f, 0b0100011);
}

}  // namespace mux_7seg
}  // namespace esphome
