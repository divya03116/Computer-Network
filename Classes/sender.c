
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr;

    char ip[20];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(server_fd, 1);

    printf("Waiting for receiver...\n");

    client_fd = accept(server_fd, NULL, NULL);

    printf("Enter IP Address: ");
    scanf("%19s", ip);

    send(client_fd, ip, sizeof(ip), 0);

    printf("IP sent successfully.\n");

    close(client_fd);
    close(server_fd);

    return 0;
}
