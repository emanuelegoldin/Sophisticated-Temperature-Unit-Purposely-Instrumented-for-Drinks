#include <stdio.h>
#include "sdkconfig.h"
#include "nvs_flash.h"
#include "wifi.h"
#include "ntp.h"
#include "temp.h"
#include "socket.h"
#include "esp_sleep.h"

#define SECONDS_DELAY       CONFIG_LPSD_SECONDS_DELAY

RTC_DATA_ATTR static bool first_execution = true;

void app_main(void)
{
    // Initialize NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    
    // Connect to wifi
    init_wifi();
    connect_to_wifi();

    if(first_execution)
    {
        first_execution = false;
        initialize_sntp();
    }

    // get timestamp
    char timestamp[64];
    get_formatted_time(timestamp, sizeof(timestamp));
    ESP_LOGI("time","current time: %s", timestamp);

    // measure temperature
    adc_config();
    float temperature = n_measurements_avg();
    char* temp = print_temperature(temperature);
    ESP_LOGI("temp", "Temperature: %s", temp);
    free(temp);

    // send data
    send_data(timestamp, temperature);

    // Enter deep sleep
    disconnect();
    adc_cleanup();
    esp_sleep_enable_timer_wakeup(SECONDS_DELAY * 1000000);
    esp_deep_sleep_start();
}
