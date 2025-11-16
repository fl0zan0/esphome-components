#pragma once

#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "si4684.h"

namespace esphome {
namespace si4684 {

template <typename... Ts> class SetFrequencyAction : public Action<Ts...> {
public:
  explicit SetFrequencyAction(si4684 *a_si4684) : si4684_(a_si4684) {}
  TEMPLATABLE_VALUE(uint64_t, frequency);
  void play(Ts... x) override {
    this->si4684_->set_frequency(this->frequency_.value(x...));
  }

protected:
  si4684 *si4684_;
};

template <typename... Ts> class SetMuteAction : public Action<Ts...> {
public:
  explicit SetMuteAction(si4684 *a_si4684) : si4684_(a_si4684) {}
  TEMPLATABLE_VALUE(bool, mute);
  void play(Ts... x) override {
    this->si4684_->set_mute(this->mute_.value(x...));
  }

protected:
  si4684 *si4684_;
};

template <typename... Ts> class SetMonoAction : public Action<Ts...> {
public:
  explicit SetMonoAction(si4684 *a_si4684) : si4684_(a_si4684) {}
  TEMPLATABLE_VALUE(bool, mono);
  void play(Ts... x) override {
    this->si4684_->set_mono(this->mono_.value(x...));
  }

protected:
  si4684 *si4684_;
};

template <typename... Ts> class SetSoftMuteAutomation : public Action<Ts...> {
public:
  explicit SetSoftMuteAutomation(si4684 *a_si4684) : si4684_(a_si4684) {}
  TEMPLATABLE_VALUE(bool, soft_mute);
  void play(Ts... x) override {
    this->si4684_->set_soft_mute(this->soft_mute_.value(x...));
  }

protected:
  si4684 *si4684_;
};

template <typename... Ts>
class SetStereoNoiseCancelingAutomation : public Action<Ts...> {
public:
  explicit SetStereoNoiseCancelingAutomation(si4684 *a_si4684)
      : si4684_(a_si4684) {}
  TEMPLATABLE_VALUE(bool, stereo_noise_canceling);
  void play(Ts... x) override {
    this->si4684_->set_stereo_noise_canceling(
        this->stereo_noise_canceling_.value(x...));
  }

protected:
  si4684 *si4684_;
};

template <typename... Ts> class SetHighCutControlAction : public Action<Ts...> {
public:
  explicit SetHighCutControlAction(si4684 *a_si4684) : si4684_(a_si4684) {}
  TEMPLATABLE_VALUE(bool, high_cut_control);
  void play(Ts... x) override {
    this->si4684_->set_high_cut_control(this->high_cut_control_.value(x...));
  }

protected:
  si4684 *si4684_;
};

} // namespace si4684
} // namespace esphome