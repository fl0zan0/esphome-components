#pragma once

#include "../si4684.h"
#include "esphome/components/switch/switch.h"
#include "esphome/core/component.h"

namespace esphome {
namespace si4684 {

enum SwitchType {
  MUTE,
  MONO,
  SOFT_MUTE,
  STEREO_NOISE_CANCELING,
  HIGH_CUT_CONTROL
};

class SI4684Switch : public switch_::Switch, public PollingComponent {
public:
  SI4684Switch() : PollingComponent(1000) {}
  void setup() override;
  void dump_config() override;
  void update() override;
  void set_type(SwitchType type) { this->type_ = type; }
  void set_parent(SI4684 *parent) { this->parent_ = parent; }

protected:
  void write_state(bool state) override;
  bool get_new_state_();

  SI4684 *parent_;
  SwitchType type_{MUTE};
};

} // namespace si4684
} // namespace esphome