
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    struct sockaddr_in receiver_addr, sender_addr;

    socklen_t addr_len = sizeof(sender_addr);

    char filename[100] = {0};
    char outputname[120];
    char buffer[1024];

    FILE *fp;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    receiver_addr.sin_family = AF_INET;
    receiver_addr.sin_port = htons(8081);
    receiver_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&receiver_addr,
         sizeof(receiver_addr));

    printf("Waiting for file...\n");

    // Receive filename
    recvfrom(sockfd, filename, sizeof(filename), 0,
             (struct sockaddr *)&sender_addr, &addr_len);

    snprintf(outputname, sizeof(outputname),
             "received_%s", filename);

    fp = fopen(outputname, "wb");

    // Receive file data
    int n;

    while (1)
    {
        n = recvfrom(sockfd, buffer, sizeof(buffer), 0,
                     (struct sockaddr *)&sender_addr, &addr_len);

        if (n == 0)
        {
            break;
        }

        fwrite(buffer, 1, n, fp);
    }

    printf("File received: %s\n", outputname);

    fclose(fp);
    close(sockfd);

    return 0;
}
