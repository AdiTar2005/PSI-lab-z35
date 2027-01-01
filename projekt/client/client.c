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

static struct pollfd fds[CLIENT_FDS_SIZE] = {
    {.fd = STDIN_FILENO, .events = POLLIN},
    {.fd = -1, .events = POLLIN},
};

static struct MessageBuffer buffer;

int connectToServer(int port)
{
    if (fds[1].fd != -1)
    {
        printf("Already connected to server.\n");
        return -1;
    }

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
    buffer.received = 0;
    printf("Connected to server.\n");
    return 0;
}

int startClient(unsigned int p, unsigned int g, int port)
{
    (void)p;
    (void)g;

    return connectToServer(port);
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

    enum ReceiveResult result = receiveMessage(fds[1].fd, &buffer);
    if (result == RECEIVE_CLOSED)
    {
        printf("--- SERVER DISCONNECTED ---\n");
        closeClient();
        return -1;
    }

    if (result == RECEIVE_COMPLETE)
    {
        int contentLength = buffer.received - HEADER_SIZE;
        if (contentLength > 0)
        {
            printf("--- MESSAGE FROM SERVER ---\n");
            printf("%.*s\n", contentLength, buffer.data + HEADER_SIZE);
            printf("--- END OF MESSAGE ---\n\n");
        }
        buffer.received = 0;
    }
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
