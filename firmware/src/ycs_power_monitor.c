/* INA226-compatible register path recovered from image 0x13DA0, 0x13E20,
 * 0x145E4 and 0x145CC. Actual board IC marking remains unverified. */
#include "ycs_power_monitor.h"
#include "hc32_ll_i2c.h"

#define MONITOR_I2C CM_I2C3
#define MONITOR_TIMEOUT 0x40000UL

static void monitor_begin(void)
{
    I2C_Cmd(MONITOR_I2C, ENABLE);
    I2C_SWResetCmd(MONITOR_I2C, ENABLE);
    I2C_SWResetCmd(MONITOR_I2C, DISABLE);
}

static int monitor_send(const uint8_t *bytes, uint32_t count)
{
    int result;
    monitor_begin();
    result = I2C_Start(MONITOR_I2C, MONITOR_TIMEOUT);
    if (result == LL_OK) {
        result = I2C_TransAddr(MONITOR_I2C, YCS_POWER_MONITOR_I2C_ADDRESS,
                               I2C_DIR_TX, MONITOR_TIMEOUT);
    }
    if (result == LL_OK) {
        result = I2C_TransData(MONITOR_I2C, bytes, count, MONITOR_TIMEOUT);
    }
    (void)I2C_Stop(MONITOR_I2C, MONITOR_TIMEOUT);
    I2C_Cmd(MONITOR_I2C, DISABLE);
    return result;
}

static int monitor_receive(uint8_t *bytes, uint32_t count)
{
    int result;
    monitor_begin();
    result = I2C_Start(MONITOR_I2C, MONITOR_TIMEOUT);
    if (result == LL_OK) {
        if (count == 1u) {
            I2C_AckConfig(MONITOR_I2C, I2C_NACK);
        }
        result = I2C_TransAddr(MONITOR_I2C, YCS_POWER_MONITOR_I2C_ADDRESS,
                               I2C_DIR_RX, MONITOR_TIMEOUT);
        if (result == LL_OK) {
            result = I2C_MasterReceiveDataAndStop(MONITOR_I2C, bytes, count,
                                                   MONITOR_TIMEOUT);
        }
        I2C_AckConfig(MONITOR_I2C, I2C_ACK);
    }
    if (result != LL_OK) {
        (void)I2C_Stop(MONITOR_I2C, MONITOR_TIMEOUT);
    }
    I2C_Cmd(MONITOR_I2C, DISABLE);
    return result;
}

int ycs_power_monitor_read16(uint8_t reg, uint16_t *value)
{
    uint8_t bytes[2] = {0, 0};
    int result;
    if (value == 0) {
        return -1;
    }
    result = monitor_send(&reg, 1);
    if (result == LL_OK) {
        result = monitor_receive(bytes, 2);
    }
    if (result == LL_OK) {
        *value = (uint16_t)((uint16_t)bytes[0] << 8 | bytes[1]);
    }
    return result;
}

int ycs_power_monitor_write16(uint8_t reg, uint16_t value)
{
    uint8_t bytes[3] = {reg, (uint8_t)(value >> 8), (uint8_t)value};
    return monitor_send(bytes, 3);
}

int ycs_power_monitor_init(void)
{
    int result = ycs_power_monitor_write16(0, 0x45ffu);
    if (result == LL_OK) {
        result = ycs_power_monitor_write16(5, 0x091au);
    }
    return result;
}

int ycs_power_monitor_sample(ycs_power_sample_t *sample)
{
    int result;
    if (sample == 0) {
        return -1;
    }
    result = ycs_power_monitor_read16(2, &sample->bus_voltage_raw);
    if (result == LL_OK) {
        result = ycs_power_monitor_read16(4, &sample->current_raw);
    }
    if (result == LL_OK) {
        result = ycs_power_monitor_read16(3, &sample->power_raw);
    }
    return result;
}

float ycs_power_bus_volts(uint16_t raw)
{
    return (float)(((double)raw * 1.25) / 1000.0);
}

float ycs_power_current_amps(uint16_t raw)
{
    float value = (float)raw * 0.18f;
    if (((int32_t)(value * 10.0f) % 10) < 5) {
        value = (value * 1000.0f) / 1000.0f;
    } else {
        value -= 1.0f;
    }
    if (value < 0.0f) {
        value = 0.0f;
    }
    return value / 1000.0f;
}

float ycs_power_watts(uint16_t raw)
{
    float value = (float)(((double)raw * 0.18 * 25.0) / 1000.0);
    return value < 0.0f ? 0.0f : value;
}
