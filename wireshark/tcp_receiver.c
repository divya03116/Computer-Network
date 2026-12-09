#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int client_fd;
    struct sockaddr_in server_addr;

    char message[20] = {0};

    client_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(client_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    recv(client_fd, message, sizeof(message), MSG_WAITALL);

    printf("Message received: %s\n", message);

    close(client_fd);

    return 0;
}