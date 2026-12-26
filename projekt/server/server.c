#include "server.h"
#include "../helper/helper.h"
#include <sys/socket.h>
#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <malloc.h>
#include <string.h>

#define DEFAULT_PORT 8080
#define LISTEN_QUEUE_SIZE 256

static int serverSocket = -1;
static int **clientSockets;

bool isServerRunning(void)
{
    return serverSocket != -1;
}

int startServer(int *PORT)
{
    int port;
    clientSockets = calloc(256, sizeof *clientSockets);
    if (PORT != NULL)
    {
        port = *PORT;
    }
    else
    {
        port = DEFAULT_PORT;
    }
    if (serverSocket != -1)
    {
        printf("Address already in use!");
        return -1;
    }
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1)
    {
        perror("socket");
        return -1;
    }

    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof opt);

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(serverSocket, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        perror("bind");
        close(serverSocket);
        return -1;
    }

    if (listen(serverSocket, LISTEN_QUEUE_SIZE) == -1)
    {
        perror("listen");
        close(serverSocket);
        return -1;
    }
    // TODO: Add poll to add new clients!
    return 0;
}

int closeServer(void)
{
    if (serverSocket == -1)
    {
        printf("Server not started.\n");
        return -1;
    }

    int i = 0;
    while (clientSockets[i] != NULL)
    {
        close(*clientSockets[i]);
        i++;
    }
    close(serverSocket);
    serverSocket = -1;
    printNotImplemented(__func__);
    return 0;
}
