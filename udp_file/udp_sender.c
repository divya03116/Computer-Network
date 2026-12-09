
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    struct sockaddr_in receiver_addr;
    socklen_t addr_len = sizeof(receiver_addr);

    char filename[100];
    char buffer[1024];

    FILE *fp;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    receiver_addr.sin_family = AF_INET;
    receiver_addr.sin_port = htons(8081);
    receiver_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter file name: ");
    scanf("%99s", filename);

    fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        printf("File not found!\n");
        close(sockfd);
        return 0;
    }

    // Send filename first
    sendto(sockfd, filename, sizeof(filename), 0,
           (struct sockaddr *)&receiver_addr, addr_len);

    // Send file data
    int n;

    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        sendto(sockfd, buffer, n, 0,
               (struct sockaddr *)&receiver_addr, addr_len);
    }

    // Send empty packet to indicate end of file
    sendto(sockfd, "", 0, 0,
           (struct sockaddr *)&receiver_addr, addr_len);

    printf("File sent successfully!\n");

    fclose(fp);
    close(sockfd);

    return 0;
}
