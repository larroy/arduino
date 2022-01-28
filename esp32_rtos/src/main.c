#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "sdkconfig.h"

#define BLINK_GPIO 2 // devkit is 2 beetle is 0 - other boards may have a different pin

esp_timer_create_args_t create_args;
esp_timer_handle_t timer_handle;

int b = 0;
void timer_expired(void *p)
{
    b = (~b) & 1;
    gpio_set_level(BLINK_GPIO, b);
    printf("timer_expired\n");
}

void app_main()
{
    gpio_pad_select_gpio(BLINK_GPIO);
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

    create_args.callback = timer_expired;
    create_args.dispatch_method = ESP_TIMER_TASK;
    create_args.name = "esp_timer";

    esp_timer_create(&create_args, &timer_handle);

    esp_timer_start_periodic(timer_handle, 1000000);

}