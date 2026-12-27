#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <malloc.h>
#include <string.h>
#include <poll.h>
#include "protocol/protocol.h"
#include "client/client.h"
#include "server/server.h"
#include "helper/helper.h"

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

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    int port = 8080;
    enum Mode mode;
    if (readConfig(argc, argv, &mode, &port) == -1)
    {
        return -1;
    };

    setInputCallback();

    char *input = malloc(sizeof *input * 256);
    char *message = malloc(sizeof *message * 256);

    printInstructions();
    printf("--- WAITING FOR INPUT ---\n");

    if (mode == MODE_SERVER)
    {
        if (startServer(&port) == -1)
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
                acceptClient();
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
            printf("Contents: ");
            readInputWithoutNewline(message, 256);
            if (strlen(message) == 0)
            {
                printf("No message was provided.\n");
                continue;
            }
            sendClientMessage(MESSAGE, message, strlen(message));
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
