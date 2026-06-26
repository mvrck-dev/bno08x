#include "sh2_hal.h"
#include <zephyr/drivers/i2c.h>
#include <zephyr/kernel.h>

#define BNO086_NODE DT_NODELABEL(bno086)
static const struct device *i2c_dev = DEVICE_DT_GET(DT_BUS(BNO086_NODE));
#define BNO086_ADDR 0x4B

static int hal_open(sh2_Hal_t *self) {
    if (!device_is_ready(i2c_dev)) return -1;
    uint8_t softreset[] = {5, 0, 1, 0, 1};
    i2c_write(i2c_dev, softreset, 5, BNO086_ADDR);
    k_msleep(300);
    return 0;
}

static void hal_close(sh2_Hal_t *self) {}

static int hal_read(sh2_Hal_t *self, uint8_t *pBuffer, unsigned len, uint32_t *t_us) {
    uint8_t header[4];
    if (i2c_read(i2c_dev, header, 4, BNO086_ADDR) != 0) return 0;
    uint16_t packet_size = ((uint16_t)header[1] << 8 | header[0]) & ~0x8000;
    if (packet_size == 0 || packet_size > len) return 0;
    if (i2c_read(i2c_dev, pBuffer, packet_size, BNO086_ADDR) != 0) return 0;
    *t_us = k_uptime_get_32() * 1000;
    return packet_size;
}

static int hal_write(sh2_Hal_t *self, uint8_t *pBuffer, unsigned len) {
    if (i2c_write(i2c_dev, pBuffer, len, BNO086_ADDR) != 0) return 0;
    return len;
}

static uint32_t hal_getTimeUs(sh2_Hal_t *self) {
    return k_uptime_get_32() * 1000;
}

void bno08x_hal_init(sh2_Hal_t *hal) {
    hal->open = hal_open;
    hal->close = hal_close;
    hal->read = hal_read;
    hal->write = hal_write;
    hal->getTimeUs = hal_getTimeUs;
}