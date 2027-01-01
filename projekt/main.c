#include "client/client.h"
#include "helper/helper.h"
#include "protocol/protocol.h"
#include "server/server.h"
#include <malloc.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

volatile sig_atomic_t running = 1;

void stop(int sig)
{
    (void)sig;
    running = 0;
}

void setInputCallback()
{
    struct sigaction sa = {0};
    sa.sa_handler = stop;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
}

static void tryAcceptClient(void)
{
    switch (acceptClient())
    {
    case ACCEPT_OK:
        printf("--- [CLIENT %d] CONNECTED ---\n", getClientId(getFdsSize() - 1));
        break;
    case ACCEPT_SERVER_FULL:
        printf("Client rejected: server is full.\n");
        break;
    case ACCEPT_FAILED:
        perror("accept");
        break;
    }
}

static int readClientId(char *input, int *clientId)
{
    for (int i = 2; i < getFdsSize(); i++)
    {
        printf("[%d] Client %d\n", getClientId(i), getClientId(i));
    }
    readInputWithoutNewline(input, 256);
    if (sscanf(input, "%d", clientId) != 1)
    {
        printf("Invalid client number!\n");
        return -1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    int port = 8080;
    int maxClients = 0;
    enum Mode mode;
    if (readConfig(argc, argv, &mode, &port, &maxClients) == -1)
    {
        return -1;
    };

    setInputCallback();

    char *input = malloc(sizeof *input * 256);
    char *message = malloc(sizeof *message * 256);

    if (mode == MODE_SERVER)
    {
        if (startServer(&port, (argc >= 4) ? &maxClients : NULL) == -1)
        {
            return 1;
        };
        printf("SERVER\n");
    }
    else if (mode == MODE_CLIENT)
    {
        if (startClient(19, 3, &port) == -1)
        {
            return 1;
        }
        printf("CLIENT\n");
    }
    
    printInstructions();
    printf("--- WAITING FOR INPUT ---\n");

    struct pollfd *fds = (mode == MODE_CLIENT) ? getClientFds() : getServerFds();

    while (running)
    {
        int fdsSize = (mode == MODE_CLIENT) ? CLIENT_FDS_SIZE : getFdsSize();
        if (poll(fds, fdsSize, -1) == -1)
        {
            continue;
        };

        if (mode == MODE_SERVER)
        {
            handleClients();

            if (fds[1].revents & POLLIN)
            {
                tryAcceptClient();
            }
        }
        else if (handleServer() == -1)
        {
            break;
        }

        if (!(fds[0].revents & (POLLIN | POLLHUP)))
        {
            continue;
        }

        if (fgets(input, 256, stdin) == NULL)
            break;
        trimNewline(input);

        if (isCommand(SEND, input))
        {
            if (mode == MODE_SERVER)
            {
                if (getFdsSize() == 2)
                {
                    printf("No connected clients!\n");
                    continue;
                }
                printf("Send to:\n[0] All\n");

                int clientId;
                if (readClientId(input, &clientId) == -1)
                {
                    continue;
                }
                int clientIndex = (clientId == 0) ? 0 : getClientIndex(clientId);
                printf("Contents: ");
                readInputWithoutNewline(message, 256);
                if (strlen(message) == 0)
                {
                    printf("No message was provided.\n");
                    continue;
                }
                sendServerMessage(clientIndex, MESSAGE, message, strlen(message));
            }
            else
            {
                printf("Contents: ");
                readInputWithoutNewline(message, 256);
                if (strlen(message) == 0)
                {
                    printf("No message was provided.\n");
                    continue;
                }
                sendClientMessage(MESSAGE, message, strlen(message));
            }
        }
        else if (isCommand(CONNECT, input))
        {
            if (mode == MODE_SERVER)
            {
                if (startServer(&port, (argc >= 4) ? &maxClients : NULL) == 0)
                {
                    printf("Server started.\n");
                }
            }
            else
            {
                connectToServer(&port);
            }
        }
        else if (isCommand(DISCONNECT, input))
        {
            if (mode == MODE_SERVER)
            {
                if (closeServer() == 0)
                {
                    printf("Server stopped.\n");
                }
            }
            else if (disconnectFromServer() == 0)
            {
                printf("Disconnected from server.\n");
            }
        }
        else if (isCommand(KICK, input))
        {
            if (mode == MODE_CLIENT)
            {
                printf("Only the server can kick clients.\n");
                continue;
            }
            if (getFdsSize() == 2)
            {
                printf("No connected clients!\n");
                continue;
            }
            printf("Kick:\n");

            int clientId;
            if (readClientId(input, &clientId) == -1)
            {
                continue;
            }
            if (kickClient(getClientIndex(clientId)) == 0)
            {
                printf("--- [CLIENT %d] KICKED ---\n", clientId);
            }
        }
        else if (isCommand(CLOSE, input))
        {
            if (mode == MODE_SERVER)
            {
                closeServer();
            }
            else if (mode == MODE_CLIENT)
            {
                closeClient();
            }
            break;
        }
        else
        {
            continue;
        }
        printf("--- WAITING FOR INPUT ---\n");
    }
    printf("\n");
    printf("End!\n");

    return 0;
}
