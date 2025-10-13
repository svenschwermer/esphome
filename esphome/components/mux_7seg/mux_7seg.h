#pragma once

#include "esphome/core/component.h"
#include "esphome/components/pcf8574/pcf8574.h"

namespace esphome {
namespace mux_7seg {

class Mux7SegComponent;

using Mux7SegWriter = std::function<void(Mux7SegComponent &)>;

class Mux7SegComponent : public PollingComponent {
 public:
  void setup() override;
  void update() override;

  void set_pcf8574(pcf8574::PCF8574Component *pcf8574) { pcf8574_ = pcf8574; }
  void set_common1_pin(GPIOPin *pin) { common_[0] = pin; }
  void set_common2_pin(GPIOPin *pin) { common_[1] = pin; }
  void set_writer(Mux7SegWriter &&writer) { this->writer_ = writer; }

  void print(float f);

 protected:
  static void isr();
  void mux();
  void ota_state();

  pcf8574::PCF8574Component *pcf8574_;
  std::array<GPIOPin*, 2> common_;
  int active_common_{0};

  optional<Mux7SegWriter> writer_;

  int buf_{0};
};

}  // namespace mux_7seg
}  // namespace esphome
