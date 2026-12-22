#include <stdio.h>
#include <signal.h>
#include "const/const.h"
#include "helper/helper.h"
#include "client/client.h"
#include "server/server.h"

volatile sig_atomic_t running = 1;

void stop(int sig)
{
    (void)sig;
    running = 0;
}

int sendMessage(enum MessageType messageType, char *message, int messageLength)
{
    (void)messageType;
    (void)message;
    (void)messageLength;
    printNotImplemented(__func__);
    return 0;
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    signal(SIGINT, stop);

    while (running)
    {
    }
    printf("\n");
    startServer();
    startClient(0, 0);
    sendMessage(MESSAGE, "ala ma kota", 11);
    printf("End!\n");

    return 0;
}