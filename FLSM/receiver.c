
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

void algorithm(char ip[], int subnet, int prefix)
{
    int r = 0;
    int newPrefix;
    int group, cnt;
    int arr[] = {128, 64, 32, 16, 8, 4, 2, 1};
    int val = 0;
    int i, total;

    char ans[20] = "";
    char originalMask[20];

    int octet[4];
    int mask[4] = {0, 0, 0, 0};
    int originalMaskOctet[4] = {0, 0, 0, 0};
    int network[4] = {0, 0, 0, 0};

    // Calculate borrowed bits
    while ((1 << r) < subnet)
    {
        r++;
    }

    newPrefix = prefix + r;

    if (prefix < 1 || prefix > 32 ||
        subnet < 1 || newPrefix > 32)
    {
        printf("Invalid input!\n");
        return;
    }

    // Calculate new subnet mask
    group = newPrefix / 8;
    cnt = newPrefix % 8;

    for (i = 0; i < group; i++)
    {
        strcat(ans, "255");
        mask[i] = 255;

        if (i < 3)
        {
            strcat(ans, ".");
        }
    }

    if (cnt > 0)
    {
        val = 0;

        for (i = 0; i < cnt; i++)
        {
            val = val + arr[i];
        }

        mask[group] = val;

        sprintf(ans + strlen(ans), "%d", val);
    }

    total = group;

    if (cnt > 0)
    {
        total++;
    }

    while (total < 4)
    {
        if (strlen(ans) > 0)
        {
            strcat(ans, ".");
        }

        strcat(ans, "0");
        total++;
    }

    // Calculate original subnet mask
    int originalGroup = prefix / 8;
    int originalCnt = prefix % 8;
    int originalVal = 0;

    for (i = 0; i < originalGroup; i++)
    {
        originalMaskOctet[i] = 255;
    }

    if (originalCnt > 0)
    {
        for (i = 0; i < originalCnt; i++)
        {
            originalVal = originalVal + arr[i];
        }

        originalMaskOctet[originalGroup] = originalVal;
    }

    sprintf(originalMask, "%d.%d.%d.%d",
            originalMaskOctet[0],
            originalMaskOctet[1],
            originalMaskOctet[2],
            originalMaskOctet[3]);

    // Extract IP octets
    sscanf(ip, "%d.%d.%d.%d",
           &octet[0], &octet[1],
           &octet[2], &octet[3]);

    // Calculate original network address
    for (i = 0; i < 4; i++)
    {
        if (i < originalGroup)
        {
            network[i] = octet[i];
        }
        else if (i == originalGroup && originalCnt > 0)
        {
            network[i] =
                (octet[i] / originalVal) * originalVal;
        }
        else
        {
            network[i] = 0;
        }
    }

    // Calculate host bits and addresses
    int hostBits = 32 - newPrefix;
    int addresses = 1;

    for (i = 0; i < hostBits; i++)
    {
        addresses = addresses * 2;
    }

    // Find changing octet and block size
    int changingOctet;
    int blockSize;

    if (cnt > 0)
    {
        changingOctet = group;
        blockSize = 256 - mask[group];
    }
    else
    {
        changingOctet = group - 1;
        blockSize = 1;
    }

    // Display results
    printf("\n========== FLSM RESULTS ==========\n");

    printf("IP Address: %s\n", ip);
    printf("Original Prefix: /%d\n", prefix);
    printf("Original Subnet Mask: %s\n", originalMask);

    printf("Original Network Address: %d.%d.%d.%d\n",
           network[0], network[1],
           network[2], network[3]);

    printf("\n--- Subnet Calculations ---\n");

    printf("Required Subnets: %d\n", subnet);
    printf("Borrowed Bits: %d\n", r);
    printf("New Prefix: /%d\n", newPrefix);
    printf("Possible Equal-Size Subnets: %d\n", 1 << r);

    printf("New Subnet Mask: %s\n", ans);
    printf("Host Bits per Subnet: %d\n", hostBits);
    printf("Total Addresses per Subnet: %d\n", addresses);

    if (hostBits >= 2)
    {
        printf("Usable Hosts per Subnet: %d\n", addresses - 2);
    }
    else
    {
        printf("Usable Hosts per Subnet: Special case\n");
    }

    // Display subnet details
    printf("\n--- Subnet Details ---\n");

    for (i = 0; i < subnet; i++)
    {
        int subnetNetwork[4];
        int broadcast[4];
        int firstHost[4];
        int lastHost[4];

        int j;

        // Copy original network
        for (j = 0; j < 4; j++)
        {
            subnetNetwork[j] = network[j];
        }

        // Add block size to changing octet
        subnetNetwork[changingOctet] =
            subnetNetwork[changingOctet] + i * blockSize;

        // Calculate broadcast address
        for (j = 0; j < 4; j++)
        {
            broadcast[j] = subnetNetwork[j];
        }

        broadcast[3] = broadcast[3] + addresses - 1;

        // Handle carry between octets
        for (j = 3; j > 0; j--)
        {
            broadcast[j - 1] =
                broadcast[j - 1] + broadcast[j] / 256;

            broadcast[j] = broadcast[j] % 256;
        }

        printf("\nSubnet %d\n", i + 1);

        printf("Network Address: %d.%d.%d.%d\n",
               subnetNetwork[0], subnetNetwork[1],
               subnetNetwork[2], subnetNetwork[3]);

        if (hostBits >= 2)
        {
            for (j = 0; j < 4; j++)
            {
                firstHost[j] = subnetNetwork[j];
                lastHost[j] = broadcast[j];
            }

            firstHost[3]++;

            lastHost[3]--;

            printf("First Usable Host: %d.%d.%d.%d\n",
                   firstHost[0], firstHost[1],
                   firstHost[2], firstHost[3]);

            printf("Last Usable Host: %d.%d.%d.%d\n",
                   lastHost[0], lastHost[1],
                   lastHost[2], lastHost[3]);

            printf("Broadcast Address: %d.%d.%d.%d\n",
                   broadcast[0], broadcast[1],
                   broadcast[2], broadcast[3]);
        }
        else
        {
            printf("Special subnet size: %d addresses\n", addresses);
        }
    }

    printf("\n--- FLSM Formulas ---\n");

    printf("Borrowed bits = smallest n where 2^n >= required subnets\n");
    printf("New prefix = original prefix + borrowed bits\n");
    printf("Block size = 256 - subnet mask octet\n");

    printf("==================================\n");
}

int main()
{
    int client_fd;
    struct sockaddr_in server_addr;

    char ip[20];
    int subnet, prefix;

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
    recv(client_fd, &subnet, sizeof(subnet), MSG_WAITALL);
    recv(client_fd, &prefix, sizeof(prefix), MSG_WAITALL);

    // Perform FLSM
    algorithm(ip, subnet, prefix);

    close(client_fd);

    return 0;
}
