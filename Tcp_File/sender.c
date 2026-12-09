
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr;

    FILE *fp;
    char filename[100];
    char buffer[1024];
    int n;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(server_fd, 1);

    printf("Waiting for receiver...\n");

    client_fd = accept(server_fd, NULL, NULL);

    printf("Receiver connected.\n");

    printf("Enter file name: ");
    scanf("%99s", filename);

    fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        printf("File not found.\n");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    send(client_fd, filename, sizeof(filename), 0);

    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        send(client_fd, buffer, n, 0);
    }

    printf("File sent successfully.\n");

    fclose(fp);

    close(client_fd);
    close(server_fd);

    return 0;
}
