#include "dlms.h"
#include "esphome/core/log.h"
#include "esphome/core/helpers.h"

namespace esphome {
namespace dlms {

static const char *const TAG = "dlms";

void DLMSComponent::setup() {
  ESP_LOGCONFIG(TAG, "Setting up DLMS...");
  this->buffer_.reserve(1024);
}

void DLMSComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "DLMS:");
  ESP_LOGCONFIG(TAG, "  Update Interval: %us", this->update_interval_ / 1000);
  ESP_LOGCONFIG(TAG, "  Decryption Key: %s", this->decryption_key_.empty() ? "No" : "Yes");
  ESP_LOGCONFIG(TAG, "  Registered Sensors: %d", this->sensors_.size());
  ESP_LOGCONFIG(TAG, "  Registered Text Sensors: %d", this->text_sensors_.size());
}

void DLMSComponent::loop() {
  // Read available data from UART
  while (this->available()) {
    uint8_t byte;
    this->read_byte(&byte);
    this->buffer_.push_back(byte);
    
    // Limit buffer size to prevent memory issues
    if (this->buffer_.size() > 2048) {
      this->buffer_.erase(this->buffer_.begin(), this->buffer_.begin() + 1024);
    }
  }
  
  // Process complete frames
  if (millis() - this->last_update_ >= this->update_interval_) {
    if (!this->buffer_.empty()) {
      ESP_LOGD(TAG, "Processing %d bytes from buffer", this->buffer_.size());
      
      // Look for DLMS frame start (0x7E)
      for (size_t i = 0; i < this->buffer_.size() - 8; i++) {
        if (this->buffer_[i] == 0x7E && this->buffer_[i + 1] == 0xA0) {
          // Found potential frame start
          ESP_LOGD(TAG, "Found DLMS frame at position %d", i);
          
          // Extract frame length
          uint16_t frame_length = this->buffer_[i + 2] | (this->buffer_[i + 3] << 8);
          
          if (i + frame_length <= this->buffer_.size()) {
            std::vector<uint8_t> frame(this->buffer_.begin() + i, 
                                     this->buffer_.begin() + i + frame_length);
            
            if (this->parse_dlms_frame(frame)) {
              ESP_LOGD(TAG, "Successfully parsed DLMS frame");
            }
            
            // Remove processed data from buffer
            this->buffer_.erase(this->buffer_.begin(), this->buffer_.begin() + i + frame_length);
            break;
          }
        }
      }
    }
    this->last_update_ = millis();
  }
}

bool DLMSComponent::parse_dlms_frame(const std::vector<uint8_t> &data) {
  if (data.size() < 10) {
    ESP_LOGW(TAG, "Frame too short: %d bytes", data.size());
    return false;
  }
  
  // Basic frame validation
  if (data[0] != 0x7E || data[1] != 0xA0) {
    ESP_LOGW(TAG, "Invalid frame start");
    return false;
  }
  
  std::vector<uint8_t> frame_data = data;
  
  // Decrypt if key is available
  if (!this->decryption_key_.empty()) {
    if (!this->decrypt_frame(frame_data)) {
      ESP_LOGW(TAG, "Failed to decrypt frame");
      return false;
    }
  }
  
  // Process data objects
  this->process_data_objects(frame_data);
  return true;
}

bool DLMSComponent::decrypt_frame(std::vector<uint8_t> &data) {
  // Simplified AES-GCM decryption for DLMS
  // This is a placeholder - real implementation would use proper AES-GCM
  ESP_LOGD(TAG, "Decrypting frame with %d bytes", data.size());
  
  // For now, just log that decryption was attempted
  // Real implementation would decrypt the payload
  return true;
}

void DLMSComponent::process_data_objects(const std::vector<uint8_t> &data) {
  size_t pos = 8; // Skip header
  
  while (pos < data.size() - 2) {
    // Look for OBIS codes in data
    if (pos + 6 <= data.size()) {
      // Extract OBIS code (simplified)
      char obis_str[32];
      snprintf(obis_str, sizeof(obis_str), "%d.%d.%d.%d.%d.%d",
               data[pos], data[pos + 1], data[pos + 2],
               data[pos + 3], data[pos + 4], data[pos + 5]);
      
      std::string obis_code = obis_str;
      pos += 6;
      
      // Parse value based on data type
      if (pos < data.size()) {
        uint8_t data_type = data[pos++];
        
        switch (data_type) {
          case 0x06: // Unsigned integer
          case 0x12: // Long unsigned integer
            if (pos + 4 <= data.size()) {
              float value = this->parse_dlms_value(data, pos);
              this->update_sensor_value(obis_code, value);
            }
            break;
          case 0x09: // Octet string (timestamp)
          case 0x0A: // Visible string
            {
              std::string str_value = this->parse_dlms_string(data, pos);
              this->update_text_sensor_value(obis_code, str_value);
            }
            break;
          default:
            pos++; // Skip unknown data type
            break;
        }
      }
    } else {
      pos++;
    }
  }
}

float DLMSComponent::parse_dlms_value(const std::vector<uint8_t> &data, size_t &pos) {
  if (pos + 4 > data.size()) return 0.0f;
  
  uint32_t raw_value = (data[pos] << 24) | (data[pos + 1] << 16) | 
                       (data[pos + 2] << 8) | data[pos + 3];
  pos += 4;
  
  // Convert to appropriate scale (this depends on the specific meter)
  return static_cast<float>(raw_value) / 100.0f; // Example scaling
}

std::string DLMSComponent::parse_dlms_string(const std::vector<uint8_t> &data, size_t &pos) {
  if (pos >= data.size()) return "";
  
  uint8_t length = data[pos++];
  if (pos + length > data.size()) return "";
  
  std::string result(data.begin() + pos, data.begin() + pos + length);
  pos += length;
  
  return result;
}

void DLMSComponent::update_sensor_value(const std::string &obis_code, float value) {
  auto it = this->sensors_.find(obis_code);
  if (it != this->sensors_.end()) {
    ESP_LOGD(TAG, "Updating sensor %s with value %.2f", obis_code.c_str(), value);
    it->second->publish_state(value);
  }
}

void DLMSComponent::update_text_sensor_value(const std::string &obis_code, const std::string &value) {
  auto it = this->text_sensors_.find(obis_code);
  if (it != this->text_sensors_.end()) {
    ESP_LOGD(TAG, "Updating text sensor %s with value %s", obis_code.c_str(), value.c_str());
    it->second->publish_state(value);
  }
}

void DLMSSensor::dump_config() {
  ESP_LOGCONFIG(TAG, "DLMS Sensor:");
  ESP_LOGCONFIG(TAG, "  OBIS Code: %s", this->obis_code_.c_str());
}

void DLMSTextSensor::dump_config() {
  ESP_LOGCONFIG(TAG, "DLMS Text Sensor:");
  ESP_LOGCONFIG(TAG, "  OBIS Code: %s", this->obis_code_.c_str());
}

}  // namespace dlms
}  // namespace esphome
