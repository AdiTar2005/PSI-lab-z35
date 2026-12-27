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

#define DEFAULT_PORT 8080
#define LISTEN_QUEUE_SIZE 256
#define MAX_CLIENTS 256
#define FIRST_CLIENT 2

static struct pollfd fds[FIRST_CLIENT + MAX_CLIENTS] = {
    {.fd = STDIN_FILENO, .events = POLLIN},
    {.fd = -1, .events = POLLIN},
};
static int nfds = FIRST_CLIENT;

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

int getServerSocket(void)
{
    return fds[1].fd;
}

void setServerSocket(int fd)
{
    fds[1].fd = fd;
}

int startServer(int *PORT)
{
    if (getServerSocket() != -1)
    {
        printf("Address already in use!");
        return -1;
    }

    int port = (PORT != NULL) ? *PORT : DEFAULT_PORT;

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

int acceptClient(void)
{
    int client = accept(getServerSocket(), NULL, NULL);
    if (client == -1)
    {
        perror("accept");
        return -1;
    }
    if (nfds == FIRST_CLIENT + MAX_CLIENTS)
    {
        close(client);
        return -1;
    }
    fds[nfds].fd = client;
    fds[nfds].events = POLLIN;
    fds[nfds].revents = 0;
    nfds++;
    return 0;
}

void handleClients(void)
{
    for (int i = nfds - 1; i >= FIRST_CLIENT; i--)
    {
        if (fds[i].revents == 0)
            continue;

        char buffer[1024];
        ssize_t n = recv(fds[i].fd, buffer, sizeof buffer, 0);
        enum MessageType *type = malloc(sizeof *type * 1);
        uint32_t *messageSize = malloc(sizeof *messageSize * 4);
        memcpy(messageSize, buffer + 1, 4);
        memcpy(type, buffer, 1);
        if (n <= 0)
        {
            close(fds[i].fd);
            fds[i] = fds[nfds - 1];
            nfds--;
            printf("Client disconnected.\n");
        }
        else if (n > 5)
        {
            printf("--- MESSAGE FROM [CLIENT %d] ---\n", i - 1);
            printf("%.*s\n", (int)(n - 5), buffer + 5);
            printf("--- END OF MESSAGE ---\n");
        }
        // printf("Received %zd bytes.\n", n);
        free(type);
        free(messageSize);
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
    unsigned char *data = malloc(sizeof *data * totalLength);
    if (data == NULL)
    {
        perror("malloc");
        return -1;
    }

    uint32_t netLength = htonl(totalLength);
    data[0] = messageType;
    memcpy(data + 1, &netLength, 4);
    memcpy(data + 5, message, messageLength);

    int result = 0;
    int first = (toFdIndex == 0) ? FIRST_CLIENT : toFdIndex;
    int last = (toFdIndex == 0) ? nfds - 1 : toFdIndex;
    for (int i = first; i <= last; i++)
    {
        if (sendMessage(fds[i].fd, data, totalLength) == -1)
            result = -1;
    }
    (void)result;
    free(data);
    return 0;
}
