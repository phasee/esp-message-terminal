#include <stdio.h>
#include <stdlib.h>
#include <time.h>                    
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "portmacro.h"
#include "recording.h"

// GPIO pins for 5 LEDS (LSB to MSB)
#define LED_BIT0 2
#define LED_BIT1 4
#define LED_BIT2 5
#define LED_BIT3 18
#define LED_BIT4 19

// GPIO pins for buttons
#define BUTTON_MAIN 21
#define BUTTON_PREV 22
#define BUTTON_NEXT 23

#define DEBOUNCE_DELAY_MS 200
#define MAX_MESSAGE_LENGTH 100

// LOG TAG
static const char *TAG = "MAIN";

// LED pins array
int led_pins[] = { LED_BIT0, LED_BIT1, LED_BIT2, LED_BIT3, LED_BIT4 };

typedef enum {
    IDLE,
    RECORDING_MODE
} TerminalState;

// Global
TerminalState current_state = IDLE;
Recording *recording = NULL;

volatile bool button_main_pressed = false;
volatile bool button_prev_pressed = false;
volatile bool button_next_pressed = false;
volatile bool system_ready = false;

void init_leds() {
    for (int i = 0; i < 5; i++) {
       int *pin = &led_pins[i]; 
       gpio_reset_pin(*pin);
       gpio_set_direction(*pin, GPIO_MODE_OUTPUT);
       gpio_set_level(*pin, 0);
    }
}

static void IRAM_ATTR button_main_isr_handler(void* arg) {
    if (system_ready) {
        button_main_pressed = true;
    }
}

void init_buttons() {
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_NEGEDGE,
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = (1ULL << BUTTON_MAIN),
        .pull_down_en = 0,
        .pull_up_en = 1
    };

    gpio_config(&io_conf);

    gpio_install_isr_service(0);

    gpio_isr_handler_add(BUTTON_MAIN, button_main_isr_handler, NULL);
}



void app_main(void) {
    ESP_LOGI(TAG, "Starting application...");

    ESP_LOGI(TAG, "Initializing buttons...");
    init_buttons();
    ESP_LOGI(TAG, "Buttons initialized");

    system_ready = true;
    ESP_LOGI(TAG, "System ready, entering main loop");

    while (1) {
        switch (current_state) {
            case IDLE:
                if (!button_main_pressed) {
                    break;
                }

                button_main_pressed = false;
                recording = start_recording();
                ESP_LOGI(TAG, "Entering RECORDING_MODE");
                current_state = RECORDING_MODE;

                vTaskDelay(DEBOUNCE_DELAY_MS / portTICK_PERIOD_MS);
                break;
            case RECORDING_MODE:
                if (!button_main_pressed 
                        && !button_prev_pressed 
                        && !button_prev_pressed) {
                    break;
                }

                if (button_main_pressed) {
                    button_main_pressed = false;

                    if (recording != NULL) {
                        destroy_recording(recording);
                    }

                    current_state = IDLE;
                    ESP_LOGI(TAG, "Entering IDLE");
                    break;
                }

                ESP_LOGI(TAG, "In recording mode");
                break;
        }

        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

