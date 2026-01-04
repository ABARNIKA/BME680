#include "bme68x_necessary_functions.h"
#include "sl_i2cspm_mikroe.h"
#include "sl_udelay.h"
#include <string.h>

// Global device address (default 0x77)
static uint8_t bme_i2c_addr = 0x77;

/************************************************************
 * Set device address externally (from app.c)
 ************************************************************/
void bme68x_set_device_address(uint8_t addr)
{
    bme_i2c_addr = addr;
}

/************************************************************
 * Correct BME68x I2C READ (Bosch API signature)
 ************************************************************/
BME68X_INTF_RET_TYPE bme68x_i2c_read(uint8_t reg_addr,
                                     uint8_t *reg_data,
                                     uint32_t len,
                                     void *intf_ptr)
{
    uint8_t addr = (*(uint8_t *)intf_ptr) << 1;

    I2C_TransferSeq_TypeDef seq;
    I2C_TransferReturn_TypeDef ret;

    seq.addr  = addr;
    seq.flags = I2C_FLAG_WRITE_READ;

    seq.buf[0].data = &reg_addr;
    seq.buf[0].len  = 1;

    seq.buf[1].data = reg_data;
    seq.buf[1].len  = len;

    ret = I2CSPM_Transfer(sl_i2cspm_mikroe, &seq);

    return (ret == i2cTransferDone) ? 0 : BME68X_E_COM_FAIL;
}

/************************************************************
 * Correct BME68x I2C WRITE
 ************************************************************/
BME68X_INTF_RET_TYPE bme68x_i2c_write(uint8_t reg_addr,
                                      const uint8_t *reg_data,
                                      uint32_t len,
                                      void *intf_ptr)
{
    uint8_t addr = (*(uint8_t *)intf_ptr) << 1;

    uint8_t buf[1 + len];
    buf[0] = reg_addr;
    memcpy(&buf[1], reg_data, len);

    I2C_TransferSeq_TypeDef seq;
    I2C_TransferReturn_TypeDef ret;

    seq.addr  = addr;
    seq.flags = I2C_FLAG_WRITE;

    seq.buf[0].data = buf;
    seq.buf[0].len  = 1 + len;

    ret = I2CSPM_Transfer(sl_i2cspm_mikroe, &seq);

    return (ret == i2cTransferDone) ? 0 : BME68X_E_COM_FAIL;
}

/************************************************************
 * Delay function required by BME68x driver
 ************************************************************/
void bme68x_delay_us(uint32_t period, void *intf_ptr)
{
    (void)intf_ptr;
    sl_udelay_wait(period);
}

/************************************************************
 * Interface initialization
 ************************************************************/
int8_t bme68x_interface_init(struct bme68x_dev *dev)
{
    if (dev == NULL)
        return BME68X_E_NULL_PTR;

    dev->intf     = BME68X_I2C_INTF;
    dev->read     = bme68x_i2c_read;
    dev->write    = bme68x_i2c_write;
    dev->delay_us = bme68x_delay_us;

    dev->intf_ptr = &bme_i2c_addr;
    dev->amb_temp = 25;

    return BME68X_OK;
}
