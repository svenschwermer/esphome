#pragma once

#ifndef USE_ESP32
#error Only compatible with ESP32
#endif

#include "esphome/core/component.h"
#include "esphome/core/hal.h"

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

namespace esphome {
namespace mux_7seg {

class Mux7SegComponent;

using Mux7SegWriter = std::function<void(Mux7SegComponent &)>;

class Mux7SegComponent : public PollingComponent {
 public:
  void setup() override;
  void update() override;

  void set_common_pin(size_t n, GPIOPin *pin) { common_[n] = pin; }
  void set_segment_pin(size_t n, GPIOPin *pin) { segment_[n] = pin; }

  void set_common_1_pin(GPIOPin *pin) { common_[0] = pin; }
  void set_common_2_pin(GPIOPin *pin) { common_[1] = pin; }
  void set_seg_a_pin(GPIOPin *pin) { segment_[0] = pin; }
  void set_seg_b_pin(GPIOPin *pin) { segment_[1] = pin; }
  void set_seg_c_pin(GPIOPin *pin) { segment_[2] = pin; }
  void set_seg_d_pin(GPIOPin *pin) { segment_[3] = pin; }
  void set_seg_e_pin(GPIOPin *pin) { segment_[4] = pin; }
  void set_seg_f_pin(GPIOPin *pin) { segment_[5] = pin; }
  void set_seg_g_pin(GPIOPin *pin) { segment_[6] = pin; }
  void set_writer(Mux7SegWriter &&writer) { this->writer_ = writer; }

  void print(float f);

 protected:
  void task();
  static void task_wrapper(void *p) { static_cast<Mux7SegComponent *>(p)->task(); }
  TaskHandle_t task_handle_{nullptr};

  std::array<GPIOPin*, 2> common_;
  std::array<GPIOPin*, 7> segment_;
  int active_common_{0};

  optional<Mux7SegWriter> writer_;

  int buf_{0};
};

}  // namespace mux_7seg
}  // namespace esphome
