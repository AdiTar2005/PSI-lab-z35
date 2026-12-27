#include "client.h"
#include "../helper/helper.h"
#include <arpa/inet.h>
#include <malloc.h>
#include <memory.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

#define DEFAULT_PORT 8080

static struct pollfd fds[CLIENT_FDS_SIZE] = {
    {.fd = STDIN_FILENO, .events = POLLIN},
    {.fd = -1, .events = POLLIN},
};

int startClient(unsigned int p, unsigned int g, int *PORT)
{
    (void)p;
    (void)g;

    int port = (PORT != NULL) ? *PORT : DEFAULT_PORT;

    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == -1)
    {
        perror("socket");
        return -1;
    }

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (connect(clientSocket, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        perror("connect");
        close(clientSocket);
        return -1;
    }

    fds[1].fd = clientSocket;
    printf("Connected to server.\n");
    return 0;
}

int closeClient()
{
    if (fds[1].fd == -1)
    {
        printf("Client not connected.\n");
        return -1;
    }

    close(fds[1].fd);
    fds[1].fd = -1;
    return 0;
}

struct pollfd *getClientFds(void)
{
    return fds;
}

int handleServer(void)
{
    if (fds[1].revents == 0)
        return 0;

    char buffer[1024];
    ssize_t n = recv(fds[1].fd, buffer, sizeof buffer, 0);
    if (n <= 0)
    {
        printf("Server disconnected.\n");
        closeClient();
        return -1;
    }

    if (n > 5)
    {
        printf("--- MESSAGE FROM SERVER ---\n");
        printf("%.*s\n", (int)(n - 5), buffer + 5);
        printf("--- END OF MESSAGE ---\n");
    }
    // printf("Received %zd bytes.\n", n);
    return 0;
}

int connectTo(char *ip, char *port)
{
    (void)ip;
    (void)port;
    printNotImplemented(__func__);
    return 0;
}

int sendClientMessage(enum MessageType messageType, char *message,
                      int messageLength)
{
    const int clientFd = fds[1].fd;
    if (clientFd == -1)
    {
        printf("Client not running!\n");
        return -1;
    }
    const int totalLength = 5 + messageLength;
    unsigned char *data = malloc(sizeof *data * totalLength);
    if (data == NULL)
    {
        perror("malloc");
        return -1;
    }

    uint32_t netLength = htonl(messageLength);
    data[0] = messageType;
    memcpy(data + 1, &netLength, 4);
    memcpy(data + 5, message, messageLength);
    int result = sendMessage(clientFd, data, totalLength);
    free(data);
    return result;
}
