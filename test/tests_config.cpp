/*
  Copyright (c) 2021-2026 Magnus
  https://github.com/mp-se/gravitymon

  Licensed under the GNU General Public License v3.0 (GPL v3) for open source use,
  or a Commercial License for proprietary use. See LICENSE and LICENSE_COMMERCIAL.
*/


#include <AUnit.h>

#include <config_gravitymon.hpp>

extern GravitymonConfig myConfig;

test(config_defaultValues) {
  float f = 4.15;
  assertEqual(myConfig.getVoltageConfig(), f);
#if defined(ESP8266)
  f = 1.59;
#elif defined(LOLIN_C3_MINI)
  f = 2.55;
#else
  f = 2.45;
#endif
  assertEqual(myConfig.getVoltageFactor(), f);

  assertEqual(myConfig.getTempFormat(), 'C');
  assertEqual(myConfig.getTempSensorAdjC(), 0.0);
  assertEqual(myConfig.getSleepInterval(), 900);
  assertEqual(myConfig.getTempSensorResolution(), 9);

  assertEqual(myConfig.getPushIntervalPost(), 0);
  assertEqual(myConfig.getPushIntervalPost2(), 0);
  assertEqual(myConfig.getPushIntervalGet(), 0);
  assertEqual(myConfig.getPushIntervalMqtt(), 0);
  assertEqual(myConfig.getPushIntervalInflux(), 0);
  assertEqual(myConfig.getPushTimeout(), 10);

  assertEqual(myConfig.getToken(), "");
  assertEqual(myConfig.getToken2(), "");

  assertEqual(myConfig.isWifiDirect(), false);
  assertEqual(myConfig.getWifiConnectionTimeout(), 30);
  assertEqual(myConfig.getWifiPortalTimeout(), 240);
}

test(config_tempFormat) {
  myConfig.setTempFormat('F');
  assertEqual(myConfig.getTempFormat(), 'F');
  myConfig.setTempFormat('C');
  assertEqual(myConfig.getTempFormat(), 'C');
  myConfig.setTempFormat('X');
  assertEqual(myConfig.getTempFormat(), 'C');
}

test(config_tempSensorResolution) {
  myConfig.setTempSensorResolution(9); 
  assertEqual(myConfig.getTempSensorResolution(), 9);
  myConfig.setTempSensorResolution(8); 
  assertEqual(myConfig.getTempSensorResolution(), 9); 

  myConfig.setTempSensorResolution(12);
  assertEqual(myConfig.getTempSensorResolution(), 12);
  myConfig.setTempSensorResolution(13);
  assertEqual(myConfig.getTempSensorResolution(), 12);
}

test(config_batterySaving) {
  myConfig.setBatterySaving(false);
  assertEqual(myConfig.isBatterySaving(), false);
  myConfig.setBatterySaving(true);
  assertEqual(myConfig.isBatterySaving(), true);
}

test(config_gravitymonValues) {
  assertEqual(myConfig.getDefaultCalibrationTemp(), 20.0);
  assertEqual(myConfig.getGyroReadCount(), 50);
  assertEqual(myConfig.getGyroReadDelay(), 3150);
  assertEqual(myConfig.getGyroSensorMovingThreashold(), 500);
  assertEqual(myConfig.getGravityUnit(), 'G');
  assertEqual(myConfig.isIgnoreLowAngles(), false);
  assertEqual(myConfig.isBatterySaving(), true);
  assertEqual(myConfig.isGyroTemp(), false);
  assertEqual(myConfig.isStorageSleep(), false);
  assertEqual(myConfig.isGravityTempAdj(), false);
}

test(config_rejects_non_positive_intervals) {
  myConfig.setSleepInterval(300);
  myConfig.setSleepInterval(0);
  assertEqual(myConfig.getSleepInterval(), 300);
  myConfig.setSleepInterval(-1);
  assertEqual(myConfig.getSleepInterval(), 300);
  myConfig.setSleepInterval(900);

  myConfig.setGyroReadCount(25);
  myConfig.setGyroReadCount(0);
  assertEqual(myConfig.getGyroReadCount(), 25);
  myConfig.setGyroReadCount(-1);
  assertEqual(myConfig.getGyroReadCount(), 25);
  myConfig.setGyroReadCount(50);
}

test(config_truncates_oversized_formula_data) {
  JsonDocument doc;
  JsonArray values = doc["formula_calculation_data"].to<JsonArray>();
  for (int i = 0; i < FORMULA_DATA_SIZE + 1; i++) {
    values[i]["a"] = i;
    values[i]["g"] = i + 1;
  }

  JsonObject config = doc.as<JsonObject>();
  myConfig.parseJson(config);

  const RawFormulaData& formula = myConfig.getFormulaData();
  assertEqual(formula.a[FORMULA_DATA_SIZE - 1],
              static_cast<double>(FORMULA_DATA_SIZE - 1));
  assertEqual(formula.g[FORMULA_DATA_SIZE - 1],
              static_cast<double>(FORMULA_DATA_SIZE));
}

test(config_gravityFormat) {
  myConfig.setGravityUnit('P');
  assertEqual(myConfig.getGravityUnit(), 'P');
  myConfig.setGravityUnit('G');
  assertEqual(myConfig.getGravityUnit(), 'G');
  myConfig.setGravityUnit('X');
  assertEqual(myConfig.getGravityUnit(), 'G');
}

test(config_gravityFormula) {
  assertEqual(myConfig.getGravityFormula(), "");
  myConfig.setGravityFormula("2+2^2");
  assertEqual(myConfig.getGravityFormula(), "2+2^2");
}

#if !defined(ESP8266)
test(config_tiltColor) {
  assertEqual(myConfig.getBleTiltColor(), "");

  myConfig.setBleTiltColor("Blue");
  assertEqual(myConfig.getBleTiltColor(), "Blue");

  myConfig.setBleTiltColor("");
  assertEqual(myConfig.getBleTiltColor(), "");
}
#endif

test(config_formulaDeviation) {
  float f = 0.01;
  assertEqual(myConfig.getMaxFormulaCreationDeviation(), f);

  myConfig.setMaxFormulaCreationDeviation(0.05);
  f = 0.05;
  assertEqual(myConfig.getMaxFormulaCreationDeviation(), f);

  myConfig.setMaxFormulaCreationDeviation(0.1);
  f = 0.1;
  assertEqual(myConfig.getMaxFormulaCreationDeviation(), f);
}

// EOF
