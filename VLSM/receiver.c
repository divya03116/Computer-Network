
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// Add block size to an IP address
void addToIP(int ip[], int value)
{
    for (int i = 3; i >= 0; i--)
    {
        ip[i] = ip[i] + value;

        value = ip[i] / 256;
        ip[i] = ip[i] % 256;
    }
}

// Print IP address
void printIP(char label[], int ip[])
{
    printf("%s: %d.%d.%d.%d\n",
           label, ip[0], ip[1], ip[2], ip[3]);
}

void algorithm(char ip[], int prefix, int subnet, int hosts[])
{
    int arr[] = {128, 64, 32, 16, 8, 4, 2, 1};

    int octet[4];
    int mask[4] = {0, 0, 0, 0};

    // Extract IP octets
    sscanf(ip, "%d.%d.%d.%d",
           &octet[0], &octet[1],
           &octet[2], &octet[3]);

    // Validate basic inputs
    if (prefix < 1 || prefix > 30 ||
        subnet < 1 || subnet > 20)
    {
        printf("Invalid input!\n");
        return;
    }

    for (int i = 0; i < 4; i++)
    {
        if (octet[i] < 0 || octet[i] > 255)
        {
            printf("Invalid IP address!\n");
            return;
        }
    }

    for (int i = 0; i < subnet; i++)
    {
        if (hosts[i] < 1)
        {
            printf("Invalid host requirement!\n");
            return;
        }
    }

    // Calculate original subnet mask
    int group = prefix / 8;
    int cnt = prefix % 8;

    for (int i = 0; i < group; i++)
    {
        mask[i] = 255;
    }

    if (cnt > 0)
    {
        for (int i = 0; i < cnt; i++)
        {
            mask[group] = mask[group] + arr[i];
        }
    }

    // Calculate original network address
    int network[4];

    for (int i = 0; i < 4; i++)
    {
        network[i] = octet[i] & mask[i];
    }

    // Sort host requirements in descending order
    for (int i = 0; i < subnet - 1; i++)
    {
        for (int j = 0; j < subnet - i - 1; j++)
        {
            if (hosts[j] < hosts[j + 1])
            {
                int temp = hosts[j];
                hosts[j] = hosts[j + 1];
                hosts[j + 1] = temp;
            }
        }
    }

    printf("\n========== VLSM RESULTS ==========\n");

    printf("Input IP Address: %s\n", ip);
    printf("Original Prefix: /%d\n", prefix);

    printf("Original Subnet Mask: %d.%d.%d.%d\n",
           mask[0], mask[1], mask[2], mask[3]);

    printIP("Original Network Address", network);

    printf("\n--- Subnet Allocations ---\n");

    // Allocate subnets
    for (int i = 0; i < subnet; i++)
    {
        int requiredAddresses = hosts[i] + 2;

        int addresses = 1;
        int hostBits = 0;

        // Calculate block size
        while (addresses < requiredAddresses)
        {
            addresses = addresses * 2;
            hostBits++;
        }

        int newPrefix = 32 - hostBits;

        if (newPrefix < prefix)
        {
            printf("\nNot enough addresses for subnet %d!\n", i + 1);
            return;
        }

        // Calculate subnet mask
        int newMask[4] = {0, 0, 0, 0};

        int fullGroups = newPrefix / 8;
        int remainingBits = newPrefix % 8;

        for (int j = 0; j < fullGroups; j++)
        {
            newMask[j] = 255;
        }

        if (remainingBits > 0)
        {
            for (int j = 0; j < remainingBits; j++)
            {
                newMask[fullGroups] =
                    newMask[fullGroups] + arr[j];
            }
        }

        // Calculate broadcast address
        int broadcast[4];

        for (int j = 0; j < 4; j++)
        {
            broadcast[j] = network[j];
        }

        addToIP(broadcast, addresses - 1);

        // Calculate first and last host
        int firstHost[4], lastHost[4];

        for (int j = 0; j < 4; j++)
        {
            firstHost[j] = network[j];
            lastHost[j] = broadcast[j];
        }

        addToIP(firstHost, 1);
        addToIP(lastHost, -1);

        printf("\nSubnet %d\n", i + 1);

        printf("Required Hosts: %d\n", hosts[i]);
        printf("New Prefix: /%d\n", newPrefix);

        printf("Subnet Mask: %d.%d.%d.%d\n",
               newMask[0], newMask[1],
               newMask[2], newMask[3]);

        printf("Block Size: %d\n", addresses);

        printIP("Network Address", network);
        printIP("First Usable Host", firstHost);
        printIP("Last Usable Host", lastHost);
        printIP("Broadcast Address", broadcast);

        // Move to next subnet
        addToIP(network, addresses);
    }

    printf("\n==================================\n");
}

int main()
{
    int client_fd;
    struct sockaddr_in server_addr;

    char ip[20];
    int prefix, subnet;
    int hosts[20];

    // Create socket
    client_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Connect to sender
    connect(client_fd, (struct sockaddr *)&server_addr,
            sizeof(server_addr));

    // Receive data
    recv(client_fd, ip, sizeof(ip), MSG_WAITALL);
    recv(client_fd, &prefix, sizeof(prefix), MSG_WAITALL);
    recv(client_fd, &subnet, sizeof(subnet), MSG_WAITALL);

    for (int i = 0; i < subnet; i++)
    {
        recv(client_fd, &hosts[i], sizeof(hosts[i]), MSG_WAITALL);
    }

    // Perform VLSM
    algorithm(ip, prefix, subnet, hosts);

    close(client_fd);

    return 0;
}
