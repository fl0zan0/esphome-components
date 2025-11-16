#include "si4684.h"
#include "esphome/core/log.h"

static const char *const TAG = "si4684";

#define SI4684_SPI_CLOCK_SPEED 2000000  // 2 MHz

void SI4684::setup() {
  ESP_LOGI(TAG, "Initialisation du SI4684 (SPI)");

  // SPI config
  spi_bus_config_t buscfg = {};
  buscfg.mosi_io_num = esphome::spi::global_spi_bus->mosi_pin_;
  buscfg.miso_io_num = esphome::spi::global_spi_bus->miso_pin_;
  buscfg.sclk_io_num = esphome::spi::global_spi_bus->clk_pin_;
  buscfg.quadwp_io_num = -1;
  buscfg.quadhd_io_num = -1;

  spi_bus_initialize(HSPI_HOST, &buscfg, SPI_DMA_CH_AUTO);

  spi_device_interface_config_t devcfg = {};
  devcfg.clock_speed_hz = SI4684_SPI_CLOCK_SPEED;
  devcfg.mode = 0;
  devcfg.spics_io_num = -1; // on gère le CS manuellement
  devcfg.queue_size = 3;

  spi_device_handle_t handle;
  spi_bus_add_device(HSPI_HOST, &devcfg, &handle);
  this->spi_ = handle;

  if (this->cs_pin_ != nullptr) {
    this->cs_pin_->setup();
    this->cs_pin_->digital_write(true);
  }

  this->power_up();
}

void SI4684::power_up() {
  ESP_LOGI(TAG, "POWER_UP…");

  uint8_t cmd[] = {
      0x01,     // POWER_UP
      0x00,     // ARG1 = 0 (DAB mode)
      0x05,     // CLOCK = 5 = crystal
      0x00      // RESERVED
  };

  this->send_command(cmd, sizeof(cmd));
  esphome::delay(50);
}

void SI4684::dab_tune(uint16_t freq_khz) {
  ESP_LOGI(TAG, "DAB_TUNE to %u kHz", freq_khz);

  uint8_t cmd[] = {
      0xB0,                 // DAB_TUNE_FREQ
      (uint8_t)(freq_khz >> 8),
      (uint8_t)(freq_khz & 0xFF),
      0x00                  // antenna=0
  };

  this->send_command(cmd, sizeof(cmd));
  esphome::delay(100);
}

void SI4684::dab_get_status() {
  uint8_t cmd[] = {0xB2, 0x00}; // DAB_GET_EVENT
  uint8_t resp[8] = {};

  this->send_command(cmd, sizeof(cmd));
  this->read_response(resp, sizeof(resp));

  uint8_t snr = resp[2];  // Exemple
  if (snr_sensor_ != nullptr)
    snr_sensor_->publish_state(snr);
}

void SI4684::send_command(const uint8_t *data, size_t len) {
  if (this->cs_pin_)
    this->cs_pin_->digital_write(false);

  spi_transaction_t t = {};
  t.length = len * 8;
  t.tx_buffer = data;
  spi_device_transmit(this->spi_, &t);

  if (this->cs_pin_)
    this->cs_pin_->digital_write(true);
}

void SI4684::read_response(uint8_t *data, size_t len) {
  if (this->cs_pin_)
    this->cs_pin_->digital_write(false);

  spi_transaction_t t = {};
  t.length = len * 8;
  t.rx_buffer = data;
  spi_device_transmit(this->spi_, &t);

  if (this->cs_pin_)
    this->cs_pin_->digital_write(true);
}

void SI4684::loop() {
  this->dab_get_status();
}

void SI4684::dump_config() {
  ESP_LOGCONFIG(TAG, "SI4684 SPI Radio");
}
