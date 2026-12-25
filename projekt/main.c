#include <stdio.h>
#include<stdlib.h>
#include <signal.h>
#include <malloc.h>
#include <string.h>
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

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    int port = 8080;
    if (argc == 2) {
        port = atoi(argv[1]);
    }

    char *input = malloc(sizeof *input * 256);

    struct sigaction sa = {0};
    sa.sa_handler = stop;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    char *message = malloc(sizeof *message * 256);

    printInstructions();

    while (running)
    {
        if (fgets(input, 256, stdin) == NULL)
            break;
        trimNewline(input);
        if (isCommand(START_SERVER, input))
        {
            startServer(&port);
        }
        else if (isCommand(START_CLIENT, input))
        {
            if (isServerRunning()) {
                printf("Server already running on this machine!\n");
                continue;
            }
            startClient(0, 0);
        }
        else if (isCommand(SEND, input))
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
            // TODO: If server/client is running -> Close server/client, Otherwise print warning message.
            closeClient();
            closeServer();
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
