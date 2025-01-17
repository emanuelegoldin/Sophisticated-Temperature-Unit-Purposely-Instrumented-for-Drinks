#ifndef NTP_H
#define NTP_H

#include <time.h>
#include <sys/time.h>
#include <esp_log.h>
#include "esp_sntp.h"
#include <esp_netif_sntp.h>

#define NTP_TAG             "NTP"
#define NTP_SERVER          "at.pool.ntp.org"
#define TIMESTAMP_FORMAT    "%Y-%m-%d %H:%M:%S"

void initialize_sntp(void);
char* get_formatted_time(char* strftime_buf, size_t buffer_size);

#endif