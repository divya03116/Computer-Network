
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int client_fd;
    struct sockaddr_in server_addr;

    char ip[20];
    int a, b, c, d;

    client_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(client_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    recv(client_fd, ip, sizeof(ip), MSG_WAITALL);

    sscanf(ip, "%d.%d.%d.%d", &a, &b, &c, &d);

    printf("\nIP Address: %s\n", ip);

    printf("\n----- IP CLASS ANALYSIS -----\n");

    if (a >= 1 && a <= 126)
    {
        printf("Class              : A\n");
        printf("Default Subnet Mask: 255.0.0.0\n");
    }
    else if (a == 127)
    {
        printf("Class              : Reserved (Loopback)\n");
        printf("Default Subnet Mask: Not applicable\n");
    }
    else if (a >= 128 && a <= 191)
    {
        printf("Class              : B\n");
        printf("Default Subnet Mask: 255.255.0.0\n");
    }
    else if (a >= 192 && a <= 223)
    {
        printf("Class              : C\n");
        printf("Default Subnet Mask: 255.255.255.0\n");
    }
    else if (a >= 224 && a <= 239)
    {
        printf("Class              : D (Multicast)\n");
        printf("Default Subnet Mask: Not applicable\n");
    }
    else if (a >= 240 && a <= 255)
    {
        printf("Class              : E (Experimental)\n");
        printf("Default Subnet Mask: Not applicable\n");
    }
    else
    {
        printf("Invalid IP Address\n");
    }

    close(client_fd);

    return 0;
}
