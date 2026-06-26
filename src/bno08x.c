#include "bno08x.h"
#include "sh2.h"
#include "sh2_err.h"
#include "sh2_SensorValue.h"
#include "sh2_hal.h"
#include <stddef.h>
#include <string.h>
#include <math.h>

static sh2_Hal_t hal;
static sh2_SensorValue_t *_sensor_value = NULL;
static bool _reset_occurred = false;
sh2_ProductIds_t bno08x_prod_ids;

static void hal_callback(void *cookie, sh2_AsyncEvent_t *pEvent) {
    if (pEvent->eventId == SH2_RESET) _reset_occurred = true;
}

static void sensor_handler(void *cookie, sh2_SensorEvent_t *event) {
    sh2_decodeSensorEvent(_sensor_value, event);
}

int bno08x_init(void) {
    bno08x_hal_init(&hal);
    int status = sh2_open(&hal, hal_callback, NULL);
    if (status != SH2_OK) return status;
    memset(&bno08x_prod_ids, 0, sizeof(bno08x_prod_ids));
    status = sh2_getProdIds(&bno08x_prod_ids);
    if (status != SH2_OK) return status;
    sh2_setSensorCallback(sensor_handler, NULL);
    return SH2_OK;
}

bool bno08x_was_reset(void) {
    bool x = _reset_occurred;
    _reset_occurred = false;
    return x;
}

int bno08x_enable_report(sh2_SensorId_t sensor_id, uint32_t interval_us) {
    sh2_SensorConfig_t config = {0};
    config.reportInterval_us = interval_us;
    return sh2_setSensorConfig(sensor_id, &config);
}

bool bno08x_get_sensor_event(sh2_SensorValue_t *value) {
    _sensor_value = value;
    value->timestamp = 0;
    sh2_service();
    return (value->timestamp != 0 || value->sensorId == SH2_GYRO_INTEGRATED_RV);
}

int bno08x_enable_all_reports(void) {
    uint32_t interval = 10000;
    if (bno08x_enable_report(SH2_ACCELEROMETER, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_GYROSCOPE_CALIBRATED, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_MAGNETIC_FIELD_CALIBRATED, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_LINEAR_ACCELERATION, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_GRAVITY, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_ROTATION_VECTOR, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_GAME_ROTATION_VECTOR, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_GEOMAGNETIC_ROTATION_VECTOR, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_ARVR_STABILIZED_RV, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_GYRO_INTEGRATED_RV, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_STEP_COUNTER, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_STABILITY_CLASSIFIER, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_RAW_ACCELEROMETER, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_RAW_GYROSCOPE, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_RAW_MAGNETOMETER, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_SHAKE_DETECTOR, interval) != SH2_OK) return -1;
    if (bno08x_enable_report(SH2_PERSONAL_ACTIVITY_CLASSIFIER, interval) != SH2_OK) return -1;
    return SH2_OK;
}

void bno08x_quaternion_to_euler(float qr, float qi, float qj, float qk,
                                 bno08x_euler_t *ypr, bool degrees) {
    float sqr = qr * qr, sqi = qi * qi, sqj = qj * qj, sqk = qk * qk;
    ypr->yaw   = atan2f(2.0f * (qi * qj + qk * qr), (sqi - sqj - sqk + sqr));
    ypr->pitch = asinf(-2.0f * (qi * qk - qj * qr) / (sqi + sqj + sqk + sqr));
    ypr->roll  = atan2f(2.0f * (qj * qk + qi * qr), (-sqi - sqj + sqk + sqr));
    if (degrees) {
        ypr->yaw   *= (180.0f / 3.14159265f);
        ypr->pitch *= (180.0f / 3.14159265f);
        ypr->roll  *= (180.0f / 3.14159265f);
    }
}

void bno08x_quaternion_to_euler_rv(sh2_RotationVectorWAcc_t *rv,
                                    bno08x_euler_t *ypr, bool degrees) {
    bno08x_quaternion_to_euler(rv->real, rv->i, rv->j, rv->k, ypr, degrees);
}

void bno08x_quaternion_to_euler_gi(sh2_GyroIntegratedRV_t *rv,
                                    bno08x_euler_t *ypr, bool degrees) {
    bno08x_quaternion_to_euler(rv->real, rv->i, rv->j, rv->k, ypr, degrees);
}