
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int client_fd;
    struct sockaddr_in server_addr;

    FILE *fp;
    char filename[100] = {0};
    char buffer[1024];
    int n;

    client_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(client_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    recv(client_fd, filename, sizeof(filename), MSG_WAITALL);

    printf("Receiving file: %s\n", filename);

    fp = fopen(filename, "wb");

    if (fp == NULL)
    {
        printf("Cannot create file.\n");
        close(client_fd);
        return 1;
    }

    while ((n = recv(client_fd, buffer, sizeof(buffer), 0)) > 0)
    {
        fwrite(buffer, 1, n, fp);
    }

    printf("File received successfully.\n");

    fclose(fp);

    close(client_fd);

    return 0;
}
