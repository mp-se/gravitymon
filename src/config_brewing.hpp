/*
 * GravityMon
 * Copyright (c) 2021-2026 Magnus
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Alternatively, this software may be used under the terms of a
 * commercial license. See LICENSE_COMMERCIAL for details.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */


#ifndef SRC_CONFIG_BREWING_HPP_
#define SRC_CONFIG_BREWING_HPP_

#include <Arduino.h>

#include <baseconfig.hpp>
#include <battery.hpp>
#include <tempsensor.hpp>
#include <utils.hpp>

// Config files from 1.x, migrated by GravitymonConfig
constexpr auto CFG_FILENAME_OLD = "/gravitymon.json";
constexpr auto CFG_FILENAME_OLD_BAK = "/gravitymon.json.bak";
constexpr auto CFG_FILENAME_HW_OLD = "/hardware.json";
constexpr auto CFG_FILENAME_HW_OLD_BAK = "/hardware.json.bak";

constexpr auto CONFIG_SKIP_SSL_ON_TEST = "skip_ssl_on_test";
constexpr auto CONFIG_CONFIG_VER = "config_version";
constexpr auto CONFIG_TOKEN = "token";
constexpr auto CONFIG_TOKEN2 = "token2";
constexpr auto CONFIG_USE_WIFI_DIRECT = "use_wifi_direct";
constexpr auto CONFIG_SLEEP_INTERVAL = "sleep_interval";
constexpr auto CONFIG_VOLTAGE_FACTOR = "voltage_factor";
constexpr auto CONFIG_VOLTAGE_CONFIG = "voltage_config";
constexpr auto CONFIG_BATTERY_TYPE = "battery_type";
constexpr auto CONFIG_TEMP_ADJ = "temp_adjustment_value";
constexpr auto CONFIG_BLE_FORMAT = "ble_format";
constexpr auto CONFIG_PUSH_INTERVAL_POST = "http_post_int";
constexpr auto CONFIG_PUSH_INTERVAL_POST2 = "http_post2_int";
constexpr auto CONFIG_PUSH_INTERVAL_GET = "http_get_int";
constexpr auto CONFIG_PUSH_INTERVAL_INFLUX = "influxdb2_int";
constexpr auto CONFIG_PUSH_INTERVAL_MQTT = "mqtt_int";
constexpr auto CONFIG_IGNORE_LOW_ANGLES = "ignore_low_angles";
constexpr auto CONFIG_BATTERY_SAVING = "battery_saving";
constexpr auto CONFIG_TEMPSENSOR_RESOLUTION = "tempsensor_resolution";
constexpr auto CONFIG_FLASH_LOGGING = "flash_logging";
constexpr auto CONFIG_BREWGRAPH = "brewgraph";

class BrewingConfig : public BaseConfig,
                      public BatteryConfigInterface,
                      public TempSensorConfigInterface {
 private:
#if defined(ESP8266)
  float _voltageFactor = 1.59;
#elif defined(ESP32C3) && defined(LOLIN_C3_MINI)
  float _voltageFactor = 2.55;
#elif defined(ESP32C3) && defined(TENSTAR_ESP32C3_SUPER_MINI) && \
    defined(WAVESHARE_ESP32C3_ZERO)
  float _voltageFactor = 1.74;
#elif defined(ESP32S2)
  float _voltageFactor = 2.45;
#elif defined(ESP32S3) && defined(LOLIN_S3_MINI)
  float _voltageFactor = 3.05;
#elif defined(ESP32S3) &&  defined(WAVESHARE_ESP32S3_ZERO)
  float _voltageFactor = 2.26;
#elif defined(ESP32)
  float _voltageFactor = 2.45;
#else
#error "Unknown platform"
#endif
  BatteryType _batteryType;

  float _voltageConfig = 4.15;
  float _tempSensorAdjC = 0;
  int _sleepInterval = 900;

  bool _wifiDirect = false;
#if defined(ESP8266)
  bool _skipSslOnTest = true;
#else
  bool _skipSslOnTest = false;
#endif

  // Push target settings
  String _token = "";
  String _token2 = "";

  int _pushIntervalPost = 0;
  int _pushIntervalPost2 = 0;
  int _pushIntervalGet = 0;
  int _pushIntervalInflux = 0;
  int _pushIntervalMqtt = 0;

  int _tempSensorResolution = 9;  // bits

  bool _brewgraph = false;  // true when the BrewGraph promo has been shown

 public:
  explicit BrewingConfig(String baseMDNS, String fileName);

  bool isBrewgraph() const { return _brewgraph; }
  void setBrewgraph(bool b) {
    _brewgraph = b;
    _saveNeeded = true;
  }

  bool isWifiDirect() const { return _wifiDirect; }
  void setWifiDirect(bool b) {
    _wifiDirect = b;
    _saveNeeded = true;
  }

  const char* getToken() const { return _token.c_str(); }
  void setToken(String s) {
    _token = s;
    _saveNeeded = true;
  }
  const char* getToken2() const { return _token2.c_str(); }
  void setToken2(String s) {
    _token2 = s;
    _saveNeeded = true;
  }

  int getSleepInterval() const { return _sleepInterval; }
  void setSleepInterval(int v) {
    if (v > 0) {
      _sleepInterval = v;
      _saveNeeded = true;
    }
  }
  void setSleepInterval(String s) {
    setSleepInterval(s.toInt());
  }

  float getVoltageFactor() const { return _voltageFactor; }
  void setVoltageFactor(float f) {
    _voltageFactor = f;
    _saveNeeded = true;
  }
  void setVoltageFactor(String s) {
    _voltageFactor = s.toFloat();
    _saveNeeded = true;
  }

  float getVoltageConfig() const { return _voltageConfig; }
  void setVoltageConfig(float f) {
    _voltageConfig = f;
    _saveNeeded = true;
  }
  void setVoltageConfig(String s) {
    _voltageConfig = s.toFloat();
    _saveNeeded = true;
  }

  BatteryType getBatteryType() const { return _batteryType; }
  void setBatteryType(int t) {
    _batteryType = (BatteryType)t;
    _saveNeeded = true;
  }

  float getTempSensorAdjC() const { return _tempSensorAdjC; }
  void setTempSensorAdjC(float f) {
    _tempSensorAdjC = f;
    _saveNeeded = true;
  }
  void setTempSensorAdjC(String s, float adjustC = 0) {
    _tempSensorAdjC = s.toFloat() + adjustC;
    _saveNeeded = true;
  }
  void setTempSensorAdjF(String s, float adjustF = 0) {
    _tempSensorAdjC = convertFtoC(s.toFloat() + adjustF);
    _saveNeeded = true;
  }

  bool isSkipSslOnTest() const { return _skipSslOnTest; }
  void setSkipSslOnTest(bool b) {
    _skipSslOnTest = b;
    _saveNeeded = true;
  }

  int getTempSensorResolution() const { return _tempSensorResolution; }
  void setTempSensorResolution(int t) {
    if (t >= 9 && t <= 12) _tempSensorResolution = t;
    _saveNeeded = true;
  }

  bool isWifiPushActive() const {
    return (hasTargetHttpPost() || hasTargetHttpPost2() || hasTargetHttpGet() ||
            hasTargetInfluxDb2() || hasTargetMqtt() || isWifiDirect())
               ? true
               : false;
  }

  int getPushIntervalPost() const { return _pushIntervalPost; }
  void setPushIntervalPost(int t) {
    _pushIntervalPost = t;
    _saveNeeded = true;
  }

  int getPushIntervalPost2() const { return _pushIntervalPost2; }
  void setPushIntervalPost2(int t) {
    _pushIntervalPost2 = t;
    _saveNeeded = true;
  }

  int getPushIntervalGet() const { return _pushIntervalGet; }
  void setPushIntervalGet(int t) {
    _pushIntervalGet = t;
    _saveNeeded = true;
  }

  int getPushIntervalInflux() const { return _pushIntervalInflux; }
  void setPushIntervalInflux(int t) {
    _pushIntervalInflux = t;
    _saveNeeded = true;
  }

  int getPushIntervalMqtt() const { return _pushIntervalMqtt; }
  void setPushIntervalMqtt(int t) {
    _pushIntervalMqtt = t;
    _saveNeeded = true;
  }

  bool isPushIntervalActive() const {
    return (_pushIntervalPost + _pushIntervalPost2 + _pushIntervalGet +
            _pushIntervalInflux + _pushIntervalMqtt) == 0
               ? false
               : true;
  }

  void createJson(JsonObject& doc) const;
  void parseJson(JsonObject& doc);
};

#endif  // SRC_CONFIG_BREWING_HPP_

// EOF
