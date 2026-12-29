/*
  Copyright (c) 2021-2026 Magnus
  https://github.com/mp-se/gravitymon

  Licensed under the GNU General Public License v3.0 (GPL v3) for open source use,
  or a Commercial License for proprietary use. See LICENSE and LICENSE_COMMERCIAL.
*/


#include <AUnit.h>

#include <main.hpp>
#include <templating.hpp>
#include <pushtarget.hpp>
#include <config_gravitymon.hpp>
#include <push_gravitymon.hpp>
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif

extern GravitymonConfig myConfig;

test(template_applyTemplate1) {
  TemplatingEngine e;
  BrewingPush p(&myConfig);
  myConfig.setMDNS("gravitymon");

  String t = p.getTemplate(BrewingPush::GRAVITY_TEMPLATE_HTTP1);
  setupTemplateEngineGravity(&myConfig, e, 45.0, 0, 1.123, 1.223, 21.2, 2.98, 3.88);
  String s = e.create(t.c_str());
  String id = myConfig.getID();
  String rssi = String(WiFi.RSSI());
  String v = "{\"name\": \"gravitymon\", \"ID\": \"" + id +
             "\", \"token\": \"\", \"interval\": 900, \"temperature\": 21.20, "
             "\"temp_units\": \"C\", \"gravity\": 1.1230, \"velocity\": 0.0, \"angle\": 45.000, "
             "\"battery\": 3.88"
             ", \"RSSI\": " + rssi + ", \"corr-gravity\": 1.2230, \"gravity-unit\": "
             "\"G\", \"run-time\": 2.98 }";
  assertEqual(s, v);
}

test(template_applyTemplate2) {
  TemplatingEngine e;
  BrewingPush p(&myConfig);
  myConfig.setMDNS("gravitymon");

  String t = p.getTemplate(BrewingPush::GRAVITY_TEMPLATE_HTTP2);
  setupTemplateEngineGravity(&myConfig, e, 45.0, 2.1, 1.123, 1.223, 21.2, 2.98, 3.88);
  String s = e.create(t.c_str());
  String id = myConfig.getID();
  String rssi = String(WiFi.RSSI());
  String v = "{\"name\": \"gravitymon\", \"ID\": \"" + id +
             "\", \"token\": \"\", \"interval\": 900, \"temperature\": 21.20, "
             "\"temp_units\": \"C\", \"gravity\": 1.1230, \"velocity\": 2.1, \"angle\": 45.000, "
             "\"battery\": 3.88"
             ", \"RSSI\": " + rssi + ", \"corr-gravity\": 1.2230, \"gravity-unit\": "
             "\"G\", \"run-time\": 2.98 }";
  assertEqual(s, v);
}

test(template_applyTemplate3) {
  TemplatingEngine e;
  BrewingPush p(&myConfig);
  myConfig.setMDNS("gravitymon");

  String t = p.getTemplate(BrewingPush::GRAVITY_TEMPLATE_HTTP3);
  setupTemplateEngineGravity(&myConfig, e, 45.0, 0.1, 1.123, 1.223, 21.2, 2.98, 3.88);
  String s = e.create(t.c_str());
  String id = myConfig.getID();
  String rssi = String(WiFi.RSSI());
  String v = "?name=gravitymon&id=" + id +
             "&token=&interval=900&temperature=21.20&temp-units=C&gravity=1."
             "1230&velocity=0.1&angle=45.000&battery=3.88"
             "&rssi=" + rssi + "&corr-gravity=1.2230&gravity-unit=G&run-time=2.98";
  assertEqual(s, v);
}

test(template_applyTemplate4) {
  TemplatingEngine e;
  BrewingPush p(&myConfig);
  myConfig.setMDNS("gravitymon");

  String t = p.getTemplate(BrewingPush::GRAVITY_TEMPLATE_INFLUX);
  setupTemplateEngineGravity(&myConfig, e, 45.0, 3.1, 1.123, 1.223, 21.2, 2.98, 3.88);
  String s = e.create(t.c_str());
  String id = myConfig.getID();
  String rssi = String(WiFi.RSSI());
  String v =
      "measurement,host=gravitymon,device=" + id +
      ",temp-format=C,gravity-format=G "
      "gravity=1.1230,velocity=3.1,corr-gravity=1.2230,angle=45.000,temp=21.20,battery=3.88"
      ",rssi=" + rssi + "\n";
  assertEqual(s, v);
}

test(template_applyTemplate5) {
  TemplatingEngine e;
  BrewingPush p(&myConfig);
  myConfig.setMDNS("gravitymon");

  String t = p.getTemplate(BrewingPush::GRAVITY_TEMPLATE_MQTT);
  setupTemplateEngineGravity(&myConfig, e, 45.0, 3.4, 1.123, 1.223, 21.2, 2.98, 3.88);
  String s = e.create(t.c_str());
  String rssi = String(WiFi.RSSI());
  String v =
      "ispindel/gravitymon/tilt:45.000|ispindel/gravitymon/"
      "temperature:21.20|ispindel/gravitymon/temp_units:C|ispindel/gravitymon/"
      "battery:3.88"
      "|ispindel/gravitymon/gravity:1.1230|ispindel/gravitymon/velocity:3.4|ispindel/gravitymon/"
      "interval:900|ispindel/gravitymon/RSSI:" + rssi + "|";
  assertEqual(s, v);
}

test(template_applyTemplate6) {
  TemplatingEngine e;
  BrewingPush p(&myConfig);
  myConfig.setMDNS("gravitymon");

  const char* tpl = 
    "<prtg><result><channel>Densite</channel><float>1</float><value>${gravity}</value></result>"
    "<result><channel>Batterie</channel><float>1</float><value>${battery}</value></result>"
    "<result><channel>Temperature</channel><float>1</float><value>${temp}</value></result></prtg>";

  setupTemplateEngineGravity(&myConfig, e, 45.0, 0, 1.123, 1.223, 21.2, 2.98, 3.88);
  String s = e.create(tpl);
  String v = "<prtg><result><channel>Densite</channel><float>1</float><value>1.1230</value></result>"
             "<result><channel>Batterie</channel><float>1</float><value>3.88</value></result>"
             "<result><channel>Temperature</channel><float>1</float><value>21.20</value></result></prtg>";
  assertEqual(s, v);
}

test(template_applyTemplate7) {
  TemplatingEngine e;
  BrewingPush p(&myConfig);
  myConfig.setMDNS("gravitymon");

  const char* tpl = 
    "${battery}-${battery-percent}";

  setupTemplateEngineGravity(&myConfig, e, 45.0, 0, 1.123, 1.223, 21.2, 2.98, 4.20);
  String s = e.create(tpl);

  // When run using charger the level should be 100%
  String v = "4.20-100.00";
  assertEqual(s, v);
}

test(template_applyTemplate8) {
  TemplatingEngine e;
  const char* tpl = "${ip-address}|${run-mode}";

  RunMode saved = runMode;

  runMode = RunMode::measurementMode;
  setupTemplateEngineGravity(&myConfig, e, 45.0, 0, 1.123, 1.223, 21.2, 2.98, 3.88);
  assertEqual(e.create(tpl), WiFi.localIP().toString() + "|measurement");

  runMode = RunMode::configurationMode;
  setupTemplateEngineGravity(&myConfig, e, 45.0, 0, 1.123, 1.223, 21.2, 2.98, 3.88);
  assertEqual(e.create(tpl), WiFi.localIP().toString() + "|configuration");

  runMode = saved;
}

// EOF
