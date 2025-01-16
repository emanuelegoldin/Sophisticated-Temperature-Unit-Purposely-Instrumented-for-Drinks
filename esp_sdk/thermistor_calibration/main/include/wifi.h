#ifndef WIFI_H
#define WIFI_H

#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"

#define WIFI_SSID           CONFIG_LPSD_WIFI_SSID
#define WIFI_PASS           CONFIG_LPSD_WIFI_PASSWORD
#define GROUP_ID            CONFIG_LPSD_GROUP_ID
#define HOST                CONFIG_LPSD_PERMASENSE_SERVER_HOST
#define PORT                CONFIG_LPSD_PERMASENSE_SERVER_PORT
#define RESISTOR            CONFIG_LPSD_RESISTOR
#define VOLTAGE             CONFIG_LPSD_VOLTAGE
#define MEASUREMENTS        CONFIG_LPSD_MEASUREMENTS
#define SECONDS_DELAY       CONFIG_LPSD_SECONDS_DELAY
#define WIFI_MAXIMUM_RETRY  CONFIG_LPSD_MAX_RETRY

static EventGroupHandle_t s_wifi_event_group;
#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT      BIT1

static const char *TAG = "wifi_station";
static int s_retry_num = 0;


void init_wifi(void);
void connect(void);
void disconnect(void);

#endif