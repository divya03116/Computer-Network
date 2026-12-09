#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    struct sockaddr_in receiver_addr;

    char message[] = "Hello";

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    receiver_addr.sin_family = AF_INET;
    receiver_addr.sin_port = htons(8081);
    receiver_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    sendto(sockfd, message, sizeof(message), 0,
           (struct sockaddr *)&receiver_addr,
           sizeof(receiver_addr));

    printf("Message sent: %s\n", message);

    close(sockfd);

    return 0;
}