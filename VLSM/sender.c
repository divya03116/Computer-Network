
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr;

    char ip[20] = "";
    int subnet, prefix;
    int hosts[20];

    // Take input
    printf("Enter Network IP Address: ");
    scanf("%19s", ip);

    printf("Enter original prefix: ");
    scanf("%d", &prefix);

    printf("Enter number of subnets: ");
    scanf("%d", &subnet);

    for (int i = 0; i < subnet; i++)
    {
        printf("Enter hosts required for subnet %d: ", i + 1);
        scanf("%d", &hosts[i]);
    }

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(server_fd, (struct sockaddr *)&server_addr,
         sizeof(server_addr));

    // Listen
    listen(server_fd, 1);

    printf("\nWaiting for receiver...\n");

    // Accept connection
    client_fd = accept(server_fd, NULL, NULL);

    // Send data
    send(client_fd, ip, sizeof(ip), 0);
    send(client_fd, &prefix, sizeof(prefix), 0);
    send(client_fd, &subnet, sizeof(subnet), 0);

    for (int i = 0; i < subnet; i++)
    {
        send(client_fd, &hosts[i], sizeof(hosts[i]), 0);
    }

    printf("\nVLSM data sent successfully!\n");

    close(client_fd);
    close(server_fd);

    return 0;
}
