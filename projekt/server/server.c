#include "server.h"
#include "../helper/helper.h"
#include <arpa/inet.h>
#include <malloc.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define LISTEN_QUEUE_SIZE 256
#define MAX_CLIENTS 256
#define FIRST_CLIENT 2

static struct pollfd fds[FIRST_CLIENT + MAX_CLIENTS] = {
    {.fd = STDIN_FILENO, .events = POLLIN},
    {.fd = -1, .events = POLLIN},
};
static int customMaxClients = MAX_CLIENTS;
static int nfds = FIRST_CLIENT;
static int clientIds[FIRST_CLIENT + MAX_CLIENTS];
static struct MessageBuffer buffers[FIRST_CLIENT + MAX_CLIENTS];
static int nextClientId = 1;

bool isServerRunning(void)
{
    return getServerSocket() != -1;
}

struct pollfd *getServerFds(void)
{
    return fds;
}

int getFdsSize(void)
{
    return nfds;
}

bool anyClientsConnected(void)
{
    return nfds > FIRST_CLIENT;
}

int getClientId(int fdIndex)
{
    return clientIds[fdIndex];
}

int getClientIndex(int clientId)
{
    for (int i = FIRST_CLIENT; i < nfds; i++)
    {
        if (clientIds[i] == clientId)
            return i;
    }
    return -1;
}

int getServerSocket(void)
{
    return fds[1].fd;
}

void setServerSocket(int fd)
{
    fds[1].fd = fd;
}

int startServer(int port, int *_customMaxClients)
{
    if (getServerSocket() != -1)
    {
        printf("Server already running.\n");
        return -1;
    }

    int maxClients = (_customMaxClients != NULL) ? *_customMaxClients : MAX_CLIENTS;
    if (maxClients <= 0 || maxClients > MAX_CLIENTS)
    {
        printf("Max clients must be between 1 and %d.\n", MAX_CLIENTS);
        return -1;
    }
    customMaxClients = maxClients;

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    setServerSocket(serverSocket);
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
        setServerSocket(-1);
        return -1;
    }

    if (listen(serverSocket, LISTEN_QUEUE_SIZE) == -1)
    {
        perror("listen");
        close(serverSocket);
        setServerSocket(-1);
        return -1;
    }
    return 0;
}

int closeServer(void)
{
    if (!isServerRunning())
    {
        printf("Server not started.\n");
        return -1;
    }

    for (int i = FIRST_CLIENT; i < nfds; i++)
    {
        close(fds[i].fd);
    }
    close(getServerSocket());
    fds[1].fd = -1;
    nfds = FIRST_CLIENT;
    return 0;
}

static void addClient(int client)
{
    fds[nfds].fd = client;
    fds[nfds].events = POLLIN;
    fds[nfds].revents = 0;
    clientIds[nfds] = nextClientId++;
    buffers[nfds].received = 0;
    nfds++;
}

static void removeClient(int fdIndex)
{
    close(fds[fdIndex].fd);
    fds[fdIndex] = fds[nfds - 1];
    clientIds[fdIndex] = clientIds[nfds - 1];
    buffers[fdIndex] = buffers[nfds - 1];
    nfds--;
}

int kickClient(int fdIndex)
{
    if (fdIndex < FIRST_CLIENT || fdIndex >= nfds)
    {
        printf("Selected client not in range!\n");
        return -1;
    }
    removeClient(fdIndex);
    return 0;
}

enum AcceptResult acceptClient(void)
{
    int client = accept(getServerSocket(), NULL, NULL);
    if (client == -1)
    {
        return ACCEPT_FAILED;
    }
    if (nfds == FIRST_CLIENT + customMaxClients)
    {
        close(client);
        return ACCEPT_SERVER_FULL;
    }
    addClient(client);
    return ACCEPT_OK;
}

void handleClients(void)
{
    for (int i = nfds - 1; i >= FIRST_CLIENT; i--)
    {
        if (fds[i].revents == 0)
            continue;

        struct MessageBuffer *buffer = &buffers[i];
        enum ReceiveResult result = receiveMessage(fds[i].fd, buffer);

        if (result == RECEIVE_CLOSED)
        {
            printf("--- [CLIENT %d] DISCONNECTED ---\n", clientIds[i]);
            removeClient(i);
        }
        else if (result == RECEIVE_COMPLETE)
        {
            int contentLength = buffer->received - HEADER_SIZE;
            if (contentLength > 0)
            {
                printf("--- MESSAGE FROM [CLIENT %d] ---\n", clientIds[i]);
                printf("%.*s\n", contentLength, buffer->data + HEADER_SIZE);
                printf("--- END OF MESSAGE ---\n\n");
            }
            buffer->received = 0;
        }
    }
}

int sendServerMessage(int toFdIndex, enum MessageType messageType,
                      char *message, int messageLength)
{
    if (!isServerRunning())
    {
        printf("Server not running!\n");
        return -1;
    }

    if (toFdIndex != 0 && (toFdIndex < FIRST_CLIENT || toFdIndex >= nfds))
    {
        printf("Selected client not in range!\n");
        return -1;
    }

    const int totalLength = 5 + messageLength;
    unsigned char *data = encodeMessage(messageType, message, messageLength);
    if (data == NULL)
        return -1;

    int result = 0;
    int first = (toFdIndex == 0) ? FIRST_CLIENT : toFdIndex;
    int last = (toFdIndex == 0) ? nfds - 1 : toFdIndex;
    for (int i = first; i <= last; i++)
    {
        if (sendMessage(fds[i].fd, data, totalLength) == -1)
            result = -1;
    }
    free(data);
    return result;
}
