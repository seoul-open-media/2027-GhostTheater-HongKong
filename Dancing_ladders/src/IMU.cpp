// ════════════════════════════════════════════════════════════════════
//  IMU.cpp — BMI270 accelerometer/gyroscope configuration
// ════════════════════════════════════════════════════════════════════
#include "Globals.h"

void setIMU() {
  // The accelerometer and gyroscope can be configured with multiple settings
  // to reduce the measurement noise. Both sensors have the following settings
  // in common:
  // .range       - Measurement range. Lower values give more resolution, but
  //                doesn't affect noise significantly, and limits the max
  //                measurement before saturating the sensor
  // .odr         - Output data rate in Hz. Lower values result in less noise,
  //                but lower sampling rates.
  // .filter_perf - Filter performance mode. Performance optimized mode
  //                results in less noise, but increased power consumption
  // .bwp         - Filter bandwidth parameter. This has several possible
  //                settings that can reduce noise, but cause signal delay
  int8_t err = BMI2_OK;

  bmi2_sens_config accelConfig;
  accelConfig.type = BMI2_ACCEL;
  accelConfig.cfg.acc.odr = BMI2_ACC_ODR_50HZ;
  accelConfig.cfg.acc.bwp = BMI2_ACC_OSR4_AVG1;
  accelConfig.cfg.acc.filter_perf = BMI2_PERF_OPT_MODE;
  accelConfig.cfg.acc.range = BMI2_ACC_RANGE_2G;
  err = imu.setConfig(accelConfig);

  bmi2_sens_config gyroConfig;
  gyroConfig.type = BMI2_GYRO;
  gyroConfig.cfg.gyr.odr = BMI2_GYR_ODR_50HZ;
  gyroConfig.cfg.gyr.bwp = BMI2_GYR_OSR4_MODE;
  gyroConfig.cfg.gyr.filter_perf = BMI2_PERF_OPT_MODE;
  gyroConfig.cfg.gyr.ois_range = BMI2_GYR_OIS_250;
  gyroConfig.cfg.gyr.range = BMI2_GYR_RANGE_125;
  gyroConfig.cfg.gyr.noise_perf = BMI2_PERF_OPT_MODE;
  err = imu.setConfig(gyroConfig);

  while (err != BMI2_OK) {
    if (err == BMI2_E_ACC_INVALID_CFG) {
      Serial.println("Accelerometer config not valid!");
    } else if (err == BMI2_E_GYRO_INVALID_CFG) {
      Serial.println("Gyroscope config not valid!");
    } else if (err == BMI2_E_ACC_GYR_INVALID_CFG) {
      Serial.println("Both configs not valid!");
    } else {
      Serial.print("Unknown error: ");
      Serial.println(err);
    }
  }
}
