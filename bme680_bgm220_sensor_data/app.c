/***************************************************************************//**
 * @file app.c
 * @brief FINAL WORKING BME680 Application for BGM220 (FLOAT OUTPUT)
 ******************************************************************************/

#define BME68X_USE_FPU       // enable float output mode

#include "sl_i2cspm_mikroe.h"
#include "sl_sleeptimer.h"
#include "bme68x.h"
#include "bme68x_necessary_functions.h"
#include <stdio.h>

static struct bme68x_dev bme;
static struct bme68x_conf conf;
static struct bme68x_heatr_conf heatr_conf;

static uint8_t dev_addr = 0x77;
static bool bme_ready = false;

static void print(const char *msg) {
    printf("%s", msg);
    fflush(stdout);
}

// -----------------------------------------------------------------------------
// Scan I2C Bus for BME680
// -----------------------------------------------------------------------------
static bool scan_i2c(void)
{
    print("Scanning I2C bus...\r\n");

    for (uint8_t addr = 1; addr < 127; addr++)
    {
        I2C_TransferSeq_TypeDef seq = {0};
        seq.addr  = addr << 1;
        seq.flags = I2C_FLAG_WRITE;

        I2C_TransferReturn_TypeDef ret =
            I2CSPM_Transfer(sl_i2cspm_mikroe, &seq);

        if (ret == i2cTransferDone)
        {
            char msg[50];
            snprintf(msg, sizeof(msg), "  Device found at 0x%02X\r\n", addr);
            print(msg);

            if (addr == 0x76 || addr == 0x77)
            {
                dev_addr = addr;
                bme68x_set_device_address(addr);
                return true;
            }
        }
    }

    print("No BME680 found!\r\n");
    return false;
}

// -----------------------------------------------------------------------------
// Init
// -----------------------------------------------------------------------------
void app_init(void)
{
    print("\r\n=== BME680 INIT START ===\r\n");

    sl_i2cspm_init_mikroe();

    if (!scan_i2c()) return;

    char msg[50];
    snprintf(msg, sizeof(msg), "  BME680 found at: 0x%02X\r\n", dev_addr);
    print(msg);

    // Correct init call
    if (bme68x_interface_init(&bme) != BME68X_OK) {
        print("Interface init failed!\r\n");
        return;
    }


    if (bme68x_init(&bme) != BME68X_OK) {
        print("bme68x_init failed!\r\n");
        return;
    }

    print("BME680 initialized! Chip ID: 0x61\r\n");

    // Oversampling
    conf.os_hum  = BME68X_OS_2X;
    conf.os_temp = BME68X_OS_8X;
    conf.os_pres = BME68X_OS_4X;
    conf.filter  = BME68X_FILTER_SIZE_3;
    conf.odr     = BME68X_ODR_NONE;

    bme68x_set_conf(&conf, &bme);

    // Heater profile
    heatr_conf.enable     = BME68X_ENABLE_GAS_MEAS_L;   // FIXED
    heatr_conf.heatr_temp = 300;   // °C
    heatr_conf.heatr_dur  = 150;   // ms
    heatr_conf.profile_len = 0;

    bme68x_set_heatr_conf(BME68X_FORCED_MODE, &heatr_conf, &bme);

    print("BME680 ready! Output every 2 seconds...\r\n\r\n");

    bme_ready = true;
}

// -----------------------------------------------------------------------------
// Read Sensor
// -----------------------------------------------------------------------------
static void read_bme680(void)
{
    if (!bme_ready) return;

    struct bme68x_data data;
    uint8_t n_fields = 0;

    bme68x_set_op_mode(BME68X_FORCED_MODE, &bme);

    uint32_t wait_us =
        bme68x_get_meas_dur(BME68X_FORCED_MODE, &conf, &bme) +
        (heatr_conf.heatr_dur * 1000);

    bme.delay_us(wait_us, bme.intf_ptr);

    if (bme68x_get_data(BME68X_FORCED_MODE, &data, &n_fields, &bme) == BME68X_OK &&
        n_fields > 0)
    {
        char buf[200];
        snprintf(buf, sizeof(buf),
                 "T: %.2f °C | H: %.2f %% | P: %.2f hPa | Gas: %.2f Ohm\r\n",
                 data.temperature,
                 data.humidity,
                 data.pressure / 100.0f,
                 data.gas_resistance);
        print(buf);
    }
}

// -----------------------------------------------------------------------------
// Loop
// -----------------------------------------------------------------------------
void app_process_action(void)
{
    static uint32_t timer_ms = 0;

    if (timer_ms >= 2000)
    {
        read_bme680();
        timer_ms = 0;
    }

    sl_sleeptimer_delay_millisecond(1);
    timer_ms++;
}
