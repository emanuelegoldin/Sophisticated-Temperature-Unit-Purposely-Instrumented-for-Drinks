#ifndef SOCKET_H
#define SOCKET_H


#include <lwip/sockets.h>
#include <lwip/netdb.h>
#include <esp_log.h>

#define SOCKET_TAG          "socket"
#define DATA_FORMAT         "%s,%d,%.2f,\n"
#define HOST                CONFIG_LPSD_SERVER_HOST
#define PORT                CONFIG_LPSD_SERVER_PORT
#define GROUP_ID            CONFIG_LPSD_GROUP_ID

void send_data(const char *timestamp, float temperature);

#endif