#pragma once

#include "esphome/core/component.h"
#include "esphome/components/uart/uart.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include <vector>
#include <map>
#include <string>

namespace esphome {
namespace dlms {

class DLMSComponent;

class DLMSSensor : public sensor::Sensor, public Component {
 public:
  void set_parent(DLMSComponent *parent) { this->parent_ = parent; }
  void set_obis_code(const std::string &obis_code) { this->obis_code_ = obis_code; }
  void dump_config() override;

 protected:
  DLMSComponent *parent_;
  std::string obis_code_;
};

class DLMSTextSensor : public text_sensor::TextSensor, public Component {
 public:
  void set_parent(DLMSComponent *parent) { this->parent_ = parent; }
  void set_obis_code(const std::string &obis_code) { this->obis_code_ = obis_code; }
  void dump_config() override;

 protected:
  DLMSComponent *parent_;
  std::string obis_code_;
};

class DLMSComponent : public Component, public uart::UARTDevice {
 public:
  void setup() override;
  void loop() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

  void set_decryption_key(const std::vector<uint8_t> &key) { this->decryption_key_ = key; }
  void set_update_interval(uint32_t update_interval) { this->update_interval_ = update_interval; }
  
  void register_sensor(const std::string &obis_code, DLMSSensor *sensor) {
    this->sensors_[obis_code] = sensor;
  }
  
  void register_text_sensor(const std::string &obis_code, DLMSTextSensor *sensor) {
    this->text_sensors_[obis_code] = sensor;
  }

 protected:
  std::vector<uint8_t> decryption_key_;
  uint32_t update_interval_{30000};
  uint32_t last_update_{0};
  std::map<std::string, DLMSSensor *> sensors_;
  std::map<std::string, DLMSTextSensor *> text_sensors_;
  std::vector<uint8_t> buffer_;
  
  bool parse_dlms_frame(const std::vector<uint8_t> &data);
  bool decrypt_frame(std::vector<uint8_t> &data);
  void process_data_objects(const std::vector<uint8_t> &data);
  float parse_dlms_value(const std::vector<uint8_t> &data, size_t &pos);
  std::string parse_dlms_string(const std::vector<uint8_t> &data, size_t &pos);
  void update_sensor_value(const std::string &obis_code, float value);
  void update_text_sensor_value(const std::string &obis_code, const std::string &value);
};

}  // namespace dlms
}  // namespace esphome
