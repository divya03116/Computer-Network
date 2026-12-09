
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main()
{
    int sock;
    struct sockaddr_in server_addr;

    int frames, tt, tp, lost;
    char message[100];
    int totalTime;

    // 1. Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1)
    {
        perror("socket");
        return 1;
    }

    // 2. Configure server address
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3. Connect
    if (connect(sock, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) == -1)
    {
        perror("connect");
        close(sock);
        return 1;
    }

    // 4. Take inputs
    printf("Enter total frames: ");
    scanf("%d", &frames);

    printf("Enter transmission time (Tt): ");
    scanf("%d", &tt);

    printf("Enter propagation time (Tp): ");
    scanf("%d", &tp);

    printf("Enter lost frame number: ");
    scanf("%d", &lost);

    // 5. Send inputs to receiver
    sprintf(message, "%d %d %d %d\n",
            frames, tt, tp, lost);

    send(sock, message, strlen(message), 0);

    // 6. Receive completion time
    recv(sock, &totalTime, sizeof(totalTime), 0);

    printf("\nTotal completion time: %d ms\n", totalTime);

    // 7. Close socket
    close(sock);

    return 0;
}
