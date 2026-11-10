
#include "led_matrix.h"

#include "is31fl3741.h"

void led_matrix_init() {
    is31fl3741_open();

    uint8_t data_rd;
    ESP_ERROR_CHECK(is31fl3741_read(0xFC, &data_rd));
    ESP_LOGI(TAG_LEDS, "good to go :) %02x\n", data_rd);

    ESP_ERROR_CHECK(is31fl3741_write(0xFE, FDH_WRITE_CMD));
    // Switch to Page 4 (Function Page)
    ESP_ERROR_CHECK(is31fl3741_write(0xFD, 0x04));
    // Set Configuration Register (0x00) to 0x01 (Normal Operation)
    ESP_ERROR_CHECK(is31fl3741_write(0x00, 0x01));
    // Set Global Current Control (0x01) to 0xFF (Max brightness)
    ESP_ERROR_CHECK(is31fl3741_write(0x01, 0x0F));

    // scaling for all leds, page 2 and 3
    ESP_ERROR_CHECK(is31fl3741_write(0xFE, FDH_WRITE_CMD)); 
    ESP_ERROR_CHECK(is31fl3741_write(0xFD, 0x02));
    for (int i = 0; i < 179; i++) {
        ESP_ERROR_CHECK(is31fl3741_write(i, 0xFF));
    }

    ESP_ERROR_CHECK(is31fl3741_write(0xFE, FDH_WRITE_CMD)); 
    ESP_ERROR_CHECK(is31fl3741_write(0xFD, 0x03));          
    for (int i = 0; i < 172; i++) {
        ESP_ERROR_CHECK(is31fl3741_write(i, 0xFF));
    }
}

// individual leds 
void led_matrix_write_led(uint16_t idx, uint8_t pwm_val) {
    uint8_t page = (idx < 180) ? 0x00 : 0x01;
    uint8_t addr = (idx < 180) ? idx : (idx - 180);

    // ESP_LOGI(TAG_LEDS, "page %d\n", page);
    
    is31fl3741_write(0xFE, FDH_WRITE_CMD); // unlock
    is31fl3741_write(0xFD, page); // set page
    is31fl3741_write(addr, pwm_val); // set value
}

/**
 * @brief led coordinate to page {0, 1} and addr
 * if scaling, offset page by 2
 * row/col 0-indext
 */
// void coord_to_mapping(led_coords_t * coords, led_mapping_t * mapping) {
//     if (coords->col <= 10u && coords->row <= 6u) {
//         mapping->page = 0x00;
//         mapping->addr = coords->col + (coords->row * 10u);
//     } else {
//         mapping->page = 0x01;

//         // bottom side of page 1
//         if (coords->col <= 10u) {
//             mapping->addr = coords->col + ((coords->row - 6u) * 10u);
//         } else {
//             mapping->addr = ((coords->col - 10u) + (coords->row * 10u)) + 0x59;
//         }
//     }
// }

// gets color data and writes to matrix
// static esp_err_t set_led_color(i2c_master_dev_handle_t dev_handle, rgb_t *data, led_coords_t *coords) {
//     if (coords->col > 13 || coords->row > 9) return ESP_FAIL;


//     // coord_to_mapping(coords, &mapping);
//     // need to scale by 13 or 9? 
//     // there is 27 led rows but user sees 9
//     // there is 13 cols, that stays the same
//     // uint16_t idx = (coords->row * 27) + coords->col;
//     // uint16_t idx = ((coords->row > 2) ? (coords->col * 10 + 12 - coords->row) : (92 + coords->col * 3 - coords->row)) * 3;
//     // uint16_t idx = (coords->col * 3) + (coords->row * 13);
//     // if (coords->col > 10) return ESP_FAIL; // TEMP
    
//     // odd led colors {g, r, b}
//     // even led colors {b, g, r}

//     if (coords->row % 2) {
//         write_matrix_led(dev_handle, idx+1, data->led_r);
//     } else {
//         write_matrix_led(dev_handle, idx+2, data->led_r);
//     }

//     // is31fl3741_register_write(dev_handle, 0xFE, FDH_WRITE_CMD); // unlock
//     // is31fl3741_register_write(dev_handle, 0xFD, mapping.page); // set page
//     // is31fl3741_register_write(dev_handle, mapping.addr, data->led_r); // set value
//     // write_matrix_led(dev_handle, idx, data->led_r);
//     // write_matrix_led(dev_handle, idx+1, data->led_g);
//     // write_matrix_led(dev_handle, idx+2, data->led_b);

//     return ESP_OK;
// }