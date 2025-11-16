#pragma once

#include "esphome.h"
#include "esphome/core/component.h"
#include "esphome/core/helpers.h"
#include "esphome/components/sensor/sensor.h"
#include "driver/spi_master.h"

class SI4684 : public esphome::Component {
public:
  SI4684() {}

  void set_snr_sensor(esphome::sensor::Sensor *sensor) { snr_sensor_ = sensor; }
  void set_cs_pin(esphome::GPIOPin *pin) { cs_pin_ = pin; }

  void setup() override;
  void loop() override;
  void dump_config() override;

  // Commandes publiques
  void power_up();
  void dab_tune(uint16_t freq_khz);
  void dab_get_status();

protected:
  void send_command(const uint8_t *data, size_t len);
  void read_response(uint8_t *data, size_t len);

  esphome::sensor::Sensor *snr_sensor_{nullptr};
  esphome::GPIOPin *cs_pin_{nullptr};

  spi_device_handle_t spi_;
};
