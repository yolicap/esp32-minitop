
#include "is31fl3741.h"

i2c_master_bus_handle_t bus_handle;
i2c_master_dev_handle_t dev_handle;

/**
* @brief i2c master initialization
* if >1 devices are integrated to the bus, we should check if bus is already init
*/
void is31fl3741_open() {

    // init i2c bus
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_CONTROLLER_NUM,
        .sda_io_num = I2C_CONTROLLER_SDA_IO,
        .scl_io_num = I2C_CONTROLLER_SCL_IO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus_handle));

    // init IS31FL3741 i2c device
    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = IS31FL3741_ADDR_W,
        .scl_speed_hz = I2C_CONTROLLER_FREQ_HZ,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_config, &dev_handle));
}

// lol
void is31fl3741_close() {
    return;
}

/**
 * @brief Read a byte from a IS31FL3741 registers
 */
esp_err_t is31fl3741_read(uint8_t reg_addr, uint8_t *data) {
    uint8_t data_tx = reg_addr;
    return i2c_master_transmit_receive(
        dev_handle, 
        &data_tx, 1, 
        data, 1, 
        -1
    );
}

/**
 * @brief Write a byte to a IS31FL3741 register
 * FDh Command Register (W)
 * - 0x00, 0x01 PWN Register
 * - 0x02, 0x03 Scaling Register
 * - 0x04 Function Register
 * FEh Command Register Write Lock (R/W)
 * F0h Interrupt Mask Register (W)
 * F1h Interrupt Status Register (R)
 * FCh ID Register  (R)
 */
esp_err_t is31fl3741_write(uint8_t reg_addr, uint8_t data) {
    uint8_t write_buf[2] = {reg_addr, data};
    return i2c_master_transmit(
        dev_handle, 
        write_buf, 
        2, 
        // I2C_CONTROLLER_TIMEOUT_MS / portTICK_PERIOD_MS
        -1
    );
}