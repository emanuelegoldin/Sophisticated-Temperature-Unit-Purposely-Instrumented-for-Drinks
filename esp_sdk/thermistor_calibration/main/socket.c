#include "socket.h"

void send_data(const char *timestamp, float temperature)
{
    struct sockaddr_in server_addr;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        ESP_LOGE(SOCKET_TAG, "Socket creation failed");
        return;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        ESP_LOGE(SOCKET_TAG, "Connection to server failed");
        close(sock);
        return;
    }

    char data[50];
    sprintf(data, DATA_FORMAT, timestamp, GROUP_ID, temperature);

    send(sock, data, strlen(data), 0);
    ESP_LOGI(SOCKET_TAG, "Data sent: %s", data);
    close(sock);
}
