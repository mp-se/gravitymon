/*
  Copyright (c) 2021-2026 Magnus
  https://github.com/mp-se/gravitymon

  Licensed under the GNU General Public License v3.0 (GPL v3) for open source use,
  or a Commercial License for proprietary use. See LICENSE and LICENSE_COMMERCIAL.
*/


#include <AUnit.h>

#include <gyro.hpp>
#include <config_gravitymon.hpp>

extern GravitymonConfig myConfig;
extern GyroSensor myGyro;

// The test config is not loaded from a file so the gyro type is not defined,
// detect the installed gyro first since setup() selects the driver from it.
static bool setupGyro() {
  myConfig.setGyroType(myGyro.detectGyro());
  // An uncalibrated gyro can be above the default limit without moving
  myConfig.setGyroSensorMovingThreashold(INT16_MAX);
  return myGyro.setup(GyroMode::GYRO_CONTINUOUS, true);
}

test(gyro_connectGyro) {
  setupGyro();
  assertEqual(myGyro.isConnected(), true);
}

test(gyro_readGyro) {
  setupGyro();
  assertEqual(myGyro.read(), true);
}

test(gyro_readGyroTemp) {
  setupGyro();
  float f = NAN;
  assertNotEqual(myGyro.getInitialSensorTempC(), f);
  assertNotEqual(myGyro.getSensorTempC(), f);
}

test(gyro_tiltLegacy) {
  // Flat on the table, Z up
  assertNear(calculateTiltAngle(0, 0, 1, false, nullptr), 90.0, 0.01);
  // Standing up, Y is the axis
  assertNear(calculateTiltAngle(0, 1, 0, false, nullptr), 0.0, 0.01);
  // 45 degrees
  assertNear(calculateTiltAngle(0, 0.7071, 0.7071, false, nullptr), 45.0, 0.01);
  // Swapped, X is the axis
  assertNear(calculateTiltAngle(1, 0, 0, true, nullptr), 0.0, 0.01);
  assertNear(calculateTiltAngle(1, 0, 0, false, nullptr), 90.0, 0.01);
  // No data
  assertNear(calculateTiltAngle(0, 0, 0, false, nullptr), 0.0, 0.01);
}

test(gyro_tiltAxisCalibration) {
  // Axis equal to Y and no bias should match the legacy calculation
  GyroAxisData ident = {0, 1, 0, 0, 0, 0};
  assertNear(calculateTiltAngle(0, 0.7071, 0.7071, false, &ident), 45.0, 0.01);
  assertNear(calculateTiltAngle(0.3, 0.5, 0.8, false, &ident),
             calculateTiltAngle(0.3, 0.5, 0.8, false, nullptr), 0.001);

  // Bias is removed before the angle is calculated
  GyroAxisData bias = {0, 1, 0, 0.03, -0.02, 0.05};
  assertNear(calculateTiltAngle(0.03, 0.7071 - 0.02, 0.7071 + 0.05, false,
                                &bias),
             45.0, 0.01);

  // Sensor mounted 2.5 degrees off around X, the case axis is then
  // (0, cos(2.5), sin(2.5)) in sensor coordinates. A case tilted 40 degrees
  // gives the same angle regardless of how its rolled.
  GyroAxisData axis = {0, 0.99905, 0.04362, 0, 0, 0};
  // roll 0:   gravity is 40 degrees from the axis towards +Z
  assertNear(calculateTiltAngle(0, 0.73728, 0.67559, false, &axis), 40.0, 0.02);
  // roll 180: gravity is 40 degrees from the axis towards -Z
  assertNear(calculateTiltAngle(0, 0.79335, -0.60876, false, &axis), 40.0,
             0.02);
  // Without the calibration the two readings are 5 degrees apart
  assertNear(calculateTiltAngle(0, 0.73728, 0.67559, false, nullptr), 42.5,
             0.02);
  assertNear(calculateTiltAngle(0, 0.79335, -0.60876, false, nullptr), 37.5,
             0.02);
}

test(gyro_axisCalibrationConfig) {
  GyroAxisData saved = myConfig.getGyroAxisCalibration();

  myConfig.setGyroAxisCalibration({0, 0, 0, 0, 0, 0});
  assertEqual(myConfig.hasGyroAxisCalibration(), false);

  JsonDocument doc;
  JsonObject obj = doc.to<JsonObject>();
  obj[CONFIG_GYRO_CALIBRATION]["nx"] = 0.01;
  obj[CONFIG_GYRO_CALIBRATION]["ny"] = 0.999;
  // Incomplete data should be ignored
  myConfig.parseJson(obj);
  assertEqual(myConfig.hasGyroAxisCalibration(), false);

  obj[CONFIG_GYRO_CALIBRATION]["nz"] = 0.04;
  obj[CONFIG_GYRO_CALIBRATION]["bx"] = 0.03;
  obj[CONFIG_GYRO_CALIBRATION]["by"] = -0.02;
  obj[CONFIG_GYRO_CALIBRATION]["bz"] = 0.05;
  myConfig.parseJson(obj);
  assertEqual(myConfig.hasGyroAxisCalibration(), true);
  assertNear(myConfig.getGyroAxisCalibration().ny, 0.999, 0.0001);
  assertNear(myConfig.getGyroAxisCalibration().by, -0.02, 0.0001);

  JsonDocument doc2;
  JsonObject obj2 = doc2.to<JsonObject>();
  myConfig.createJson(obj2);

  // Floats are written as raw json, so read them back the same way as a client
  String json;
  serializeJson(doc2, json);
  JsonDocument parsed;
  deserializeJson(parsed, json);
  assertNear(parsed[CONFIG_GYRO_CALIBRATION]["bz"].as<float>(), 0.05, 0.0001);

  myConfig.setGyroAxisCalibration(saved);
}

test(gyro_axisCalibrationConfigOldFormat) {
  // A config from before the axis calibration only has the offsets, it must
  // load and leave the device without axis calibration.
  GyroAxisData savedAxis = myConfig.getGyroAxisCalibration();
  RawGyroData savedOffsets = myConfig.getGyroCalibration();

  myConfig.setGyroAxisCalibration({0, 0, 0, 0, 0, 0});

  JsonDocument doc;
  JsonObject obj = doc.to<JsonObject>();
  obj[CONFIG_GYRO_CALIBRATION]["ax"] = 11;
  obj[CONFIG_GYRO_CALIBRATION]["ay"] = -12;
  obj[CONFIG_GYRO_CALIBRATION]["az"] = 13;
  obj[CONFIG_GYRO_CALIBRATION]["gx"] = -14;
  obj[CONFIG_GYRO_CALIBRATION]["gy"] = 15;
  obj[CONFIG_GYRO_CALIBRATION]["gz"] = -16;
  myConfig.parseJson(obj);

  assertEqual(myConfig.hasGyroAxisCalibration(), false);
  assertEqual(static_cast<int>(myConfig.getGyroCalibration().ax), 11);
  assertEqual(static_cast<int>(myConfig.getGyroCalibration().ay), -12);
  assertEqual(static_cast<int>(myConfig.getGyroCalibration().az), 13);
  assertEqual(static_cast<int>(myConfig.getGyroCalibration().gx), -14);
  assertEqual(static_cast<int>(myConfig.getGyroCalibration().gy), 15);
  assertEqual(static_cast<int>(myConfig.getGyroCalibration().gz), -16);

  myConfig.setGyroAxisCalibration(savedAxis);
  myConfig.setGyroCalibration(savedOffsets);
}

test(gyro_axisCalibrationSharesObjectWithOffsets) {
  // Offsets and axis calibration are stored in the same json object, writing
  // one must not affect the other.
  GyroAxisData savedAxis = myConfig.getGyroAxisCalibration();
  RawGyroData savedOffsets = myConfig.getGyroCalibration();

  myConfig.setGyroCalibration({21, -22, 23, -24, 25, -26});
  myConfig.setGyroAxisCalibration({0.01, 0.999, 0.04, 0.03, -0.02, 0.05});

  JsonDocument doc;
  JsonObject obj = doc.to<JsonObject>();
  myConfig.createJson(obj);

  // Floats are written as raw json, so read them back the same way as a client
  String json;
  serializeJson(doc, json);
  JsonDocument parsed;
  deserializeJson(parsed, json);

  JsonObject cal = parsed[CONFIG_GYRO_CALIBRATION];
  assertEqual(cal["ax"].as<int>(), 21);
  assertEqual(cal["ay"].as<int>(), -22);
  assertEqual(cal["az"].as<int>(), 23);
  assertEqual(cal["gx"].as<int>(), -24);
  assertEqual(cal["gy"].as<int>(), 25);
  assertEqual(cal["gz"].as<int>(), -26);
  assertNear(cal["nx"].as<float>(), 0.01, 0.0001);
  assertNear(cal["ny"].as<float>(), 0.999, 0.0001);
  assertNear(cal["nz"].as<float>(), 0.04, 0.0001);
  assertNear(cal["bx"].as<float>(), 0.03, 0.0001);
  assertNear(cal["by"].as<float>(), -0.02, 0.0001);
  assertNear(cal["bz"].as<float>(), 0.05, 0.0001);

  // Round trip into a clean state
  myConfig.setGyroCalibration({0, 0, 0, 0, 0, 0});
  myConfig.setGyroAxisCalibration({0, 0, 0, 0, 0, 0});
  JsonObject parsedObj = parsed.as<JsonObject>();
  myConfig.parseJson(parsedObj);
  assertEqual(static_cast<int>(myConfig.getGyroCalibration().gz), -26);
  assertNear(myConfig.getGyroAxisCalibration().nz, 0.04, 0.0001);

  myConfig.setGyroAxisCalibration(savedAxis);
  myConfig.setGyroCalibration(savedOffsets);
}

test(gyro_axisCalibrationValidity) {
  GyroAxisData saved = myConfig.getGyroAxisCalibration();

  // The axis is only used when it is (close to) a unit vector
  myConfig.setGyroAxisCalibration({0, 0, 0, 0, 0, 0});
  assertEqual(myConfig.hasGyroAxisCalibration(), false);
  myConfig.setGyroAxisCalibration({0, 0, 0, 0.03, -0.02, 0.05});
  assertEqual(myConfig.hasGyroAxisCalibration(), false);
  myConfig.setGyroAxisCalibration({0, 0.5, 0, 0, 0, 0});  // length^2 = 0.25
  assertEqual(myConfig.hasGyroAxisCalibration(), false);
  myConfig.setGyroAxisCalibration({0, 1, 0, 0, 0, 0});
  assertEqual(myConfig.hasGyroAxisCalibration(), true);
  myConfig.setGyroAxisCalibration({0.6, 0.8, 0, 0, 0, 0});
  assertEqual(myConfig.hasGyroAxisCalibration(), true);

  myConfig.setGyroAxisCalibration(saved);
}

test(gyro_tiltEdgeCases) {
  GyroAxisData axis = {0, 1, 0, 0, 0, 0};

  // No data and bias equal to the reading gives no vector, return 0
  assertNear(calculateTiltAngle(0, 0, 0, false, &axis), 0.0, 0.01);
  GyroAxisData bias = {0, 1, 0, 0.1, 0.2, 0.3};
  assertNear(calculateTiltAngle(0.1, 0.2, 0.3, false, &bias), 0.0, 0.01);

  // Rounding can give a projection slightly above 1, must not become NaN
  float a = calculateTiltAngle(0, 1.00001, 0, false, &axis);
  assertEqual(isnan(a), false);
  assertNear(a, 0.0, 0.01);

  // The direction of the axis does not matter, only the angle to it
  GyroAxisData flipped = {0, -1, 0, 0, 0, 0};
  assertNear(calculateTiltAngle(0, 0.7071, 0.7071, false, &flipped), 45.0,
             0.01);

  // With axis calibration the swapXY setting is not used, the axis decides
  GyroAxisData xaxis = {1, 0, 0, 0, 0, 0};
  assertNear(calculateTiltAngle(1, 0, 0, false, &xaxis), 0.0, 0.01);
  assertNear(calculateTiltAngle(1, 0, 0, true, &xaxis), 0.0, 0.01);
}

test(gyro_readAcceleration) {
  // The acceleration from the last valid read is exposed for the UI, in g
  setupGyro();
  assertEqual(myGyro.read(), true);

  float x = myGyro.getAccelX(), y = myGyro.getAccelY(), z = myGyro.getAccelZ();
  float len = sqrt(x * x + y * y + z * z);
  assertNear(len, 1.0, 0.2);  // The device is at rest so it should be about 1 g
}

// EOF
