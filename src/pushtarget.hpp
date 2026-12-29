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


#ifndef SRC_PUSHTARGET_HPP_
#define SRC_PUSHTARGET_HPP_

#ifndef ESPFWK_DISABLE_WIFI

#include <basepush.hpp>
#include <config_brewing.hpp>
#include <templating.hpp>

#if defined(PRESSUREMON) || defined(GATEWAY)
extern const char iPressureHttpPostFormat[] PROGMEM;
extern const char iPressureHttpGetFormat[] PROGMEM;
extern const char iPressureInfluxDbFormat[] PROGMEM;
extern const char iPressureMqttFormat[] PROGMEM;
#endif
#if defined(GRAVITYMON) || defined(GATEWAY)
extern const char iGravityHttpPostFormat[] PROGMEM;
extern const char iGravityHttpGetFormat[] PROGMEM;
extern const char iGravityInfluxDbFormat[] PROGMEM;
extern const char iGravityMqttFormat[] PROGMEM;
#endif

constexpr auto PUSHINT_FILENAME = "/push.dat";

constexpr auto TPL_TEMP_NULL = "${temp-null}";
constexpr auto TPL_GRAVITY_NULL = "${gravity-null}";
constexpr auto TPL_GRAVITY_CORR_NULL = "${corr-gravity-null}";
constexpr auto TPL_TILT_NULL = "${tilt-null}";
constexpr auto TPL_PRESSURE_NULL = "${pressure-null}";
constexpr auto TPL_PRESSURE1_NULL = "${pressure1-null}";

constexpr auto TPL_MDNS = "${mdns}";
constexpr auto TPL_ID = "${id}";
constexpr auto TPL_TOKEN = "${token}";
constexpr auto TPL_TOKEN2 = "${token2}";
constexpr auto TPL_SLEEP_INTERVAL = "${sleep-interval}";
constexpr auto TPL_TEMP = "${temp}";
constexpr auto TPL_TEMP_C = "${temp-c}";
constexpr auto TPL_TEMP_F = "${temp-f}";
constexpr auto TPL_TEMP_UNITS = "${temp-unit}";  // C or F
constexpr auto TPL_BATTERY = "${battery}";
constexpr auto TPL_BATTERY_PERCENT = "${battery-percent}";
constexpr auto TPL_RSSI = "${rssi}";
constexpr auto TPL_RUN_TIME = "${run-time}";
constexpr auto TPL_APP_VER = "${app-ver}";
constexpr auto TPL_IP_ADDRESS = "${ip-address}";
constexpr auto TPL_RUN_MODE = "${run-mode}";  // measurement or configuration
constexpr auto TPL_ANGLE = "${angle}";
constexpr auto TPL_TILT = "${tilt}";  // same as angle
constexpr auto TPL_VELOCITY = "${velocity}";
constexpr auto TPL_GRAVITY = "${gravity}";
constexpr auto TPL_GRAVITY_G = "${gravity-sg}";
constexpr auto TPL_GRAVITY_P = "${gravity-plato}";
constexpr auto TPL_GRAVITY_CORR = "${corr-gravity}";
constexpr auto TPL_GRAVITY_CORR_G = "${corr-gravity-sg}";
constexpr auto TPL_GRAVITY_CORR_P = "${corr-gravity-plato}";
constexpr auto TPL_GRAVITY_UNIT = "${gravity-unit}";  // G or P
constexpr auto TPL_PRESSURE = "${pressure}";
constexpr auto TPL_PRESSURE1 = "${pressure1}";
constexpr auto TPL_PRESSURE_PSI = "${pressure-psi}";
constexpr auto TPL_PRESSURE1_PSI = "${pressure1-psi}";
constexpr auto TPL_PRESSURE_BAR = "${pressure-bar}";
constexpr auto TPL_PRESSURE1_BAR = "${pressure1-bar}";
constexpr auto TPL_PRESSURE_KPA = "${pressure-kpa}";
constexpr auto TPL_PRESSURE1_KPA = "${pressure1-kpa}";
constexpr auto TPL_PRESSURE_UNIT = "${pressure-unit}";  // PSI, BAR, KPA
constexpr auto TPL_APP_BUILD = "${app-build}";

constexpr auto TPL_GRAVITY_FNAME_POST = "/http-1.tpl";
constexpr auto TPL_GRAVITY_FNAME_POST2 = "/http-2.tpl";
constexpr auto TPL_GRAVITY_FNAME_GET = "/http-3.tpl";
constexpr auto TPL_GRAVITY_FNAME_INFLUXDB = "/influxdb.tpl";
constexpr auto TPL_GRAVITY_FNAME_MQTT = "/mqtt.tpl";

constexpr auto TPL_PRESSURE_FNAME_POST = "/http-p1.tpl";
constexpr auto TPL_PRESSURE_FNAME_POST2 = "/http-p2.tpl";
constexpr auto TPL_PRESSURE_FNAME_GET = "/http-p3.tpl";
constexpr auto TPL_PRESSURE_FNAME_INFLUXDB = "/influxdb-p.tpl";
constexpr auto TPL_PRESSURE_FNAME_MQTT = "/mqtt-p.tpl";

constexpr auto TPL_TEMPERATURE_FNAME_POST = "/http-t1.tpl";
constexpr auto TPL_TEMPERATURE_FNAME_POST2 = "/http-t2.tpl";
constexpr auto TPL_TEMPERATURE_FNAME_GET = "/http-t3.tpl";
constexpr auto TPL_TEMPERATURE_FNAME_INFLUXDB = "/influxdb-t.tpl";
constexpr auto TPL_TEMPERATURE_FNAME_MQTT = "/mqtt-t.tpl";

#if defined(GRAVITYMON) || defined(GATEWAY)
extern const char iGravityHttpPostFormat[] PROGMEM;
extern const char iGravityHttpGetFormat[] PROGMEM;
extern const char iGravityInfluxDbFormat[] PROGMEM;
extern const char iGravityMqttFormat[] PROGMEM;
#endif

#if defined(PRESSUREMON) || defined(GATEWAY)
extern const char iPressureHttpPostFormat[] PROGMEM;
extern const char iPressureHttpGetFormat[] PROGMEM;
extern const char iPressureInfluxDbFormat[] PROGMEM;
extern const char iPressureMqttFormat[] PROGMEM;
#endif

#if defined(TEMPMON) || defined(GATEWAY)
extern const char iTemperatureHttpPostFormat[] PROGMEM;
extern const char iTemperatureHttpGetFormat[] PROGMEM;
extern const char iTemperatureInfluxDbFormat[] PROGMEM;
extern const char iTemperatureMqttFormat[] PROGMEM;
#endif

class BrewingPush : public BasePush {
 private:
  BrewingConfig* _brewingConfig;
  String _baseTemplate;

 public:
  explicit BrewingPush(BrewingConfig* brewingConfig);

  enum Templates {
#if defined(GRAVITYMON) || defined(GATEWAY)
    GRAVITY_TEMPLATE_HTTP1 = 0,
    GRAVITY_TEMPLATE_HTTP2 = 1,
    GRAVITY_TEMPLATE_HTTP3 = 2,
    GRAVITY_TEMPLATE_INFLUX = 3,
    GRAVITY_TEMPLATE_MQTT = 4,
#endif

#if defined(PRESSUREMON) || defined(GATEWAY)
    PRESSURE_TEMPLATE_HTTP1 = 10,
    PRESSURE_TEMPLATE_HTTP2 = 11,
    PRESSURE_TEMPLATE_HTTP3 = 12,
    PRESSURE_TEMPLATE_INFLUX = 13,
    PRESSURE_TEMPLATE_MQTT = 14,
#endif

#if defined(TEMPMON) || defined(GATEWAY)
    TEMPERATURE_TEMPLATE_HTTP1 = 20,
    TEMPERATURE_TEMPLATE_HTTP2 = 21,
    TEMPERATURE_TEMPLATE_HTTP3 = 22,
    TEMPERATURE_TEMPLATE_INFLUX = 23,
    TEMPERATURE_TEMPLATE_MQTT = 24,
#endif
  };

  enum MeasurementType {
#if defined(GRAVITYMON) || defined(GATEWAY)
    GRAVITY = 0,
#endif
#if defined(PRESSUREMON) || defined(GATEWAY)
    PRESSURE = 1,
#endif
#if defined(TEMPMON) || defined(GATEWAY)
    TEMPERATURE = 2,
#endif
  };

  void sendAll(TemplatingEngine& engine, MeasurementType type,
               bool enableHttpPost = true, bool enableHttpPost2 = true,
               bool enableHttpGet = true, bool enableInfluxdb2 = true,
               bool enableMqtt = true);
  const char* getTemplate(Templates t, bool useDefaultTemplate = false);
  void clearTemplate() { _baseTemplate.clear(); }
  int getLastCode() { return _lastResponseCode; }
  bool getLastSuccess() { return _lastSuccess; }
};

class PushIntervalTracker {
 private:
  BrewingConfig* _brewingConfig;

  int _counters[5] = {0, 0, 0, 0, 0};
  void update(const int index, const int defaultValue);

 public:
  explicit PushIntervalTracker(BrewingConfig* brewingConfig)
      : _brewingConfig(brewingConfig) {}

  bool useHttp1() { return _counters[0] == 0 ? true : false; }
  bool useHttp2() { return _counters[1] == 0 ? true : false; }
  bool useHttp3() { return _counters[2] == 0 ? true : false; }
  bool useInflux() { return _counters[3] == 0 ? true : false; }
  bool useMqtt() { return _counters[4] == 0 ? true : false; }
  void load();
  void save();
};

#endif  // ESPFWK_DISABLE_WIFI

#endif  // SRC_PUSHTARGET_HPP_

// EOF
