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

enum Mode
{
    MODE_SERVER,
    MODE_CLIENT
};

void stop(int sig)
{
    (void)sig;
    running = 0;
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    int port = 8080;
    enum Mode mode;
    if (argc >= 2)
    {
        char *modeStr = argv[1];
        if (isCommand(SERVER, modeStr))
        {
            mode = MODE_SERVER;
        }
        else if (isCommand(CLIENT, modeStr))
        {
            mode = MODE_CLIENT;
        }
        else
        {
            printf("Unkown mode!\n");
            return -1;
        }
    }
    else
    {
        printf("Mode not specified!\n");
        return -1;
    }
    if (argc == 3)
    {
        port = atoi(argv[2]);
    }

    char *input = malloc(sizeof *input * 256);

    struct sigaction sa = {0};
    sa.sa_handler = stop;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    char *message = malloc(sizeof *message * 256);

    printInstructions();

    if (mode == MODE_SERVER)
    {
        startServer(&port);
    }
    else if (mode == MODE_CLIENT)
    {
        startClient(19, 3);
    }

    struct pollfd *fds = getFds();

    while (running)
    {
        if (poll(getFds(), getFdsSize(), -1) == -1)
        {
            continue;
        };
        handleClients();

        if (fds[1].revents & POLLIN)
        {
            acceptClient();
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
            sendMessage(MESSAGE, message, strlen(message));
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
    }
    printf("\n");
    printf("End!\n");

    return 0;
}
