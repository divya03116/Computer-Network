#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    struct sockaddr_in receiver_addr, sender_addr;

    char message[20] = {0};
    socklen_t addr_len = sizeof(sender_addr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    receiver_addr.sin_family = AF_INET;
    receiver_addr.sin_port = htons(8081);
    receiver_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&receiver_addr, sizeof(receiver_addr));

    printf("UDP Receiver waiting for message...\n");

    recvfrom(sockfd, message, sizeof(message), 0,
             (struct sockaddr *)&sender_addr, &addr_len);

    printf("Message received: %s\n", message);

    close(sockfd);

    return 0;
}