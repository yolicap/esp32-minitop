/*
 * Author: yolicap
 */

#include <stdio.h>
#include "esp_err.h"
#include "esp_wifi_types_generic.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "esp_http_server.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "nvs_flash.h"

#include "driver/gpio.h"

#include "led_matrix.h"

static const char *TAG = "MINITOP";
static const char *TAG_WIFI = "WIFI_INFO";

// ***** KEY MATRIX CONFIGS *****
#define ROWS 2
#define COLS 3

// TODO GPIO values are arbitrary as of now. needs to be updated
#define GPIO_OUTPUT_IO_0 21
#define GPIO_OUTPUT_IO_1 22
#define GPIO_OUTPUT_PIN_SEL  ((1ULL<<GPIO_OUTPUT_IO_0) | (1ULL<<GPIO_OUTPUT_IO_1))

#define GPIO_INPUT_IO_0 18
#define GPIO_INPUT_IO_1 19
#define GPIO_INPUT_IO_2 20
#define GPIO_INPUT_PIN_SEL  ((1ULL<<GPIO_INPUT_IO_0) | (1ULL<<GPIO_INPUT_IO_1) | (1ULL<<GPIO_INPUT_IO_2))

// TODO
gpio_num_t row_pins[ROWS] = {GPIO_INPUT_IO_0, GPIO_INPUT_IO_1};
gpio_num_t col_pins[COLS] = {GPIO_INPUT_IO_0, GPIO_INPUT_IO_1, GPIO_INPUT_IO_2};

typedef struct {
    uint8_t row;
    uint8_t col;
} key_event_t;

// QueueHandle_t key_event_queue;

// void led_matrix_task(void *arg) {
//     key_event_t event;

//     uint8_t frame[16] = {0};

//     while (1)
//     {
//         if (xQueueReceive(event_queue, &event, portMAX_DELAY))
//         {
//             int index = event.row * COLS + event.col;

//             frame[index] ^= 1;

//             led_matrix_write(frame, sizeof(frame));
//         }
//     }
// }

// void keyscan_task(void *arg) {
//     key_event_t event;

//     while (1) {
//         for (int r = 0; r < ROWS; r++) {
//             // set to low
//             gpio_set_level(row_pins[r], 0);

//             for (int c = 0; c < COLS; c++) {
//                 // if signal low, col is being pressed
//                 if (gpio_get_level(col_pins[c]) == 0) {
//                     event.row = r;
//                     event.col = c;

//                     xQueueSend(key_event_queue, &event, 0);
//                     vTaskDelay(pdMS_TO_TICKS(200)); // debounce
//                 }
//             }
//             // set signal back to high
//             gpio_set_level(row_pins[r], 1);
//         }

//         vTaskDelay(pdMS_TO_TICKS(10));
//     }
// }

void key_matrix_init() {
    gpio_config_t row_conf = {
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = GPIO_OUTPUT_PIN_SEL
    };

    gpio_config(&row_conf);

    // pull up means input always read high unless there is a low signal
    gpio_config_t col_conf = {
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pin_bit_mask = GPIO_INPUT_PIN_SEL
    };

    gpio_config(&col_conf);

    for(int i=0;i<ROWS;i++)
        gpio_set_level(row_pins[i],1);
}

esp_err_t led_handler(httpd_req_t *req) {
    char resp[64];

    snprintf(resp, sizeof(resp), "LED command received");

    httpd_resp_send(req, resp, HTTPD_RESP_USE_STRLEN);

    return ESP_OK;
}

void http_server_task(void *arg) {
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;

    ESP_LOGI(TAG, "Starting server on port: '%d'", config.server_port);
    if (httpd_start(&server, &config) == ESP_OK) {
        ESP_LOGI(TAG, "Registering URI handlers");
        httpd_uri_t uri = {
            .uri = "/led",
            .method = HTTP_GET,
            .handler = led_handler
        };

        httpd_register_uri_handler(server, &uri);
    }

    ESP_LOGI(TAG, "HTTP task done!");
    vTaskDelete(NULL);
}

static void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data) {
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        printf("Wi-Fi started! Now attempting to connect...\n");
        esp_wifi_connect(); // This actually triggers the connection
    } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        printf("Disconnected. Retrying...\n");
        esp_wifi_connect(); // Optional: Auto-reconnect logic
    }else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI(TAG_WIFI, "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));
    }
}

esp_err_t wifi_init(){
    ESP_ERROR_CHECK(esp_netif_init());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t init_config = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&init_config);

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = "", // DONT PUSH ME BREH
            .password = "", // DONT PUSH ME BREH
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,
        },
    };

    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(WIFI_IF_STA, &wifi_config);

    esp_event_handler_instance_t instance_got_ip;
    esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL, NULL);
    esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL, &instance_got_ip);

    esp_wifi_start();
    return ESP_OK;
}

void app_main() {

    // ESP_ERROR_CHECK(nvs_flash_init());
    // ESP_ERROR_CHECK(esp_event_loop_create_default());

    // key_matrix_init();
    // key_event_queue = xQueueCreate(10, sizeof(key_event_t));

    // xTaskCreate(
    //     led_matrix_task,
    //     "led_matrix_task",
    //     4096,
    //     NULL,
    //     5,
    //     NULL
    // );

    // xTaskCreate(
    //     keyscan_task,
    //     "keyscan_task",
    //     2048,
    //     NULL,
    //     5,
    //     NULL
    // );

    // ESP_ERROR_CHECK(wifi_init());
    // // TODO: only if wifi connected
    // xTaskCreate(
    //     http_server_task,
    //     "http_server_task",
    //     4096,
    //     NULL,
    //     4,
    //     NULL
    // );
    // ESP_LOGI(TAG, "web app started");

    led_matrix_init();
    ESP_LOGI(TAG, "led matrix initialized");

    // led_coords_t coords;
    // rgb_t data;

    // data.led_r = 0xFF;
    // data.led_g = 0x00;
    // data.led_b = 0x00;

    // write_matrix_led(dev_handle, 0, data.led_r);
    // // write_matrix_led(dev_handle, 1, data.led_g);
    // // write_matrix_led(dev_handle, 2, data.led_b);
        
    // while (true) {
    //     // for (uint16_t idx = 0; idx < 351; idx+=3) {
    //     for (uint16_t idx = 0; idx < 351; idx++) {
    //         // coords.row = idx % 13;
    //         // coords.col = idx / 13;
    //         // if ((idx/3) % 2) {
    //         //     write_matrix_led(dev_handle, idx+1, data.led_r);
    //         // } else {
    //         //     write_matrix_led(dev_handle, idx+2, data.led_r);
    //         // }

    //         write_matrix_led(dev_handle, idx, 0x7f);
    //         vTaskDelay(pdMS_TO_TICKS(300));
    //         write_matrix_led(dev_handle, idx, 0x00);
    //         ESP_LOGI(TAG, "at index %d\n", idx);
    //     }

    //     // for (uint8_t row = 0; row < 9u; row++){
    //     //     for (uint8_t col = 0; col < 13u; col++) {
    //     //         coords.row = row;
    //     //         coords.col = col;

    //     //         set_led_color(dev_handle, &data, &coords);
    //     //         vTaskDelay(pdMS_TO_TICKS(300));
    //     //     }
    //     // }
    //     // data.led_r = ~data.led_r;
    // }
}