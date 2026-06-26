#pragma once
#include "sh2.h"
#include "sh2_SensorValue.h"
#include "sh2_hal.h"
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    float yaw;
    float pitch;
    float roll;
} bno08x_euler_t;

extern sh2_ProductIds_t bno08x_prod_ids;

void bno08x_hal_init(sh2_Hal_t *hal);
int  bno08x_init(void);
bool bno08x_was_reset(void);
int  bno08x_enable_report(sh2_SensorId_t sensor_id, uint32_t interval_us);
int  bno08x_enable_all_reports(void);
bool bno08x_get_sensor_event(sh2_SensorValue_t *value);
void bno08x_quaternion_to_euler(float qr, float qi, float qj, float qk, bno08x_euler_t *ypr, bool degrees);
void bno08x_quaternion_to_euler_rv(sh2_RotationVectorWAcc_t *rv, bno08x_euler_t *ypr, bool degrees);
void bno08x_quaternion_to_euler_gi(sh2_GyroIntegratedRV_t *rv, bno08x_euler_t *ypr, bool degrees);