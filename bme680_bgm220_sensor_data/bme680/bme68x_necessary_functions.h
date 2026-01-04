#ifndef BME68X_NECESSARY_FUNCTIONS_H
#define BME68X_NECESSARY_FUNCTIONS_H

#include "bme68x.h"
#include <stdint.h>

BME68X_INTF_RET_TYPE bme68x_i2c_read(uint8_t reg_addr,
                                     uint8_t *reg_data,
                                     uint32_t len,
                                     void *intf_ptr);

BME68X_INTF_RET_TYPE bme68x_i2c_write(uint8_t reg_addr,
                                      const uint8_t *reg_data,
                                      uint32_t len,
                                      void *intf_ptr);


void bme68x_delay_us(uint32_t period, void *intf_ptr);

int8_t bme68x_interface_init(struct bme68x_dev *bme);

// NEW helper to update device addr
void bme68x_set_device_address(uint8_t addr);

#endif
