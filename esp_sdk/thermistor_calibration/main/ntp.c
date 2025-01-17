#include "ntp.h"

void initialize_sntp()
{
    esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG_MULTIPLE(1,
                           ESP_SNTP_SERVER_LIST(NTP_SERVER) );
    esp_netif_sntp_init(&config);
    time_t now = 0;
    struct tm timeinfo = {0};
    while (timeinfo.tm_year < (2020 - 1900)) {
        ESP_LOGI(NTP_TAG, "Waiting for system time to be set...");
        vTaskDelay(2000 / portTICK_PERIOD_MS);
        time(&now);
        localtime_r(&now, &timeinfo);
    }
    ESP_LOGI(NTP_TAG, "Time synchronized");
}

char* get_formatted_time(char* strftime_buf, size_t buffer_size)
{
    time_t now;
    struct tm timeinfo;

    time(&now);
    localtime_r(&now, &timeinfo);
    strftime(strftime_buf, buffer_size, TIMESTAMP_FORMAT, &timeinfo);
    return strftime_buf;
}