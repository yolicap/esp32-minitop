#ifndef _IS31FL3741_H_
#define _IS31FL3741_H_

#include "esp_err.h"
#include "driver/i2c_master.h"

// FROM IS31FL3741 STEMMA (LED MATRIX) DOCS:
// fSCL Serial-clock frequency - 400 - 1000 kHz
// TODO: GPIO should have its own header 
// ***** I2C CONFIGS *****
#define I2C_CONTROLLER_SCL_IO GPIO_NUM_8 
#define I2C_CONTROLLER_SDA_IO GPIO_NUM_9
#define I2C_CONTROLLER_NUM I2C_NUM_0
#define I2C_CONTROLLER_TX_BUF_DISABLE 0
#define I2C_CONTROLLER_RX_BUF_DISABLE 0   
#define I2C_FREQ_HZ_MAX 1000000 // max speed of IS31FL3741 STEMMA (1000kHz)
#define I2C_FREQ_HZ_MIN 400000 // min speed of IS31FL3741 STEMMA (400kHz)
#define TEMP 100000
#define I2C_CONTROLLER_FREQ_HZ TEMP
#define I2C_CONTROLLER_TIMEOUT_MS       1000

/*
* A0 - 0 to write, 1 to read
* A7:A3 - 01100 hard coded
* A2:A1 - ADDR connected to GND, ADDR = 00
*/
#define IS31FL3741_ADDR_W 0x30
// #define IS31FL3741_ADDR_R 0x61
// #define IS31FL3741_ADDR_W 0x00

#define PWN1_R 0x00
#define PWN2_R 0x01
#define LED1_R 0x02
#define LED2_R 0x03
#define FUNC_R 0x04

#define FDH_WRITE_CMD 0xC5

// gamma correction or whatever the fuck that means
#define RED_GAMMA 0xFF
#define GREEN_GAMMA 0x64
#define BLUE_GAMMA 0x8C

void is31fl3741_open();

void is31fl3741_close();

esp_err_t is31fl3741_read(uint8_t reg_addr, uint8_t *data);

esp_err_t is31fl3741_write(uint8_t reg_addr, uint8_t data);

// void is31fl3741_ioctl();

#endif