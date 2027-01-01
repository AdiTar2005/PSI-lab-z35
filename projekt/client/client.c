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

int connectToServer(int *PORT)
{
    if (fds[1].fd != -1)
    {
        printf("Already connected to server.\n");
        return -1;
    }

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

int startClient(unsigned int p, unsigned int g, int *PORT)
{
    (void)p;
    (void)g;

    return connectToServer(PORT);
}

int disconnectFromServer(void)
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

int closeClient()
{
    return disconnectFromServer();
}

struct pollfd *getClientFds(void)
{
    return fds;
}

int handleServer(void)
{
    if (fds[1].revents == 0)
        return 0;

    enum MessageType type;
    uint32_t messageSize;
    char message[1024];
    int n = decodeMessage(fds[1].fd, &type, message, &messageSize);
    if (n <= 0)
    {
        printf("--- SERVER DISCONNECTED ---\n");
        closeClient();
        return -1;
    }

    if (n > 5)
    {
        printf("--- MESSAGE FROM SERVER ---\n");
        printf("%.*s\n", n - 5, message);
        printf("--- END OF MESSAGE ---\n\n");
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
    unsigned char *data = encodeMessage(messageType, message, messageLength);
    if (data == NULL)
        return -1;

    int result = sendMessage(clientFd, data, totalLength);
    free(data);
    return result;
}
