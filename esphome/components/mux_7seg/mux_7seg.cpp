#include "mux_7seg.h"
#include "esphome/core/hal.h"

namespace esphome {
namespace mux_7seg {

static const char *const TAG = "mux_7seg";

static const size_t TASK_STACK_SIZE = 4096;
static const ssize_t TASK_PRIORITY = 2;

// Segment look-up table (A = LSB, G = MSB)
static const char lut[10] = {
  [0] = 0b0111111,
  [1] = 0b0000110,
  [2] = 0b1011011,
  [3] = 0b1001111,
  [4] = 0b1100110,
  [5] = 0b1101101,
  [6] = 0b1111101,
  [7] = 0b0000111,
  [8] = 0b1111111,
  [9] = 0b1101111,
};

void Mux7SegComponent::setup() {
  for (auto pin : common_)
    pin->setup();
  for (auto pin : segment_)
    pin->setup();

  xTaskCreate(task_wrapper, "mux_7seg", TASK_STACK_SIZE, this,
    TASK_PRIORITY, &task_handle_);
  if (this->task_handle_ == nullptr)
    ESP_LOGE(TAG, "Task failed to start");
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

void Mux7SegComponent::task() {
  while (1) {
    int buf = buf_;

    common_[active_common_]->digital_write(false);

    int shift = (active_common_ == 0) ? 0 : 8;
    segment_[0]->digital_write((buf >> shift++) & 0x1);
    segment_[1]->digital_write((buf >> shift++) & 0x1);
    segment_[2]->digital_write((buf >> shift++) & 0x1);
    segment_[3]->digital_write((buf >> shift++) & 0x1);
    segment_[4]->digital_write((buf >> shift++) & 0x1);
    segment_[5]->digital_write((buf >> shift++) & 0x1);
    segment_[6]->digital_write((buf >> shift) & 0x1);

    active_common_ = (active_common_ + 1) % common_.size();
    common_[active_common_]->digital_write(true);

    vTaskDelay(pdMS_TO_TICKS(1));
  }
}

}  // namespace mux_7seg
}  // namespace esphome
