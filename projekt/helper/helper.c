#include "helper.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printNotImplemented(const char *func)
{
    printf("Func %s%s%s not implemented yet!\n", BOLD, func, RESET);
}

void readInputWithoutNewline(char *input, int inputSize)
{
    fgets(input, inputSize, stdin);
    trimNewline(input);
}

static void printCommand(const char *name, const char *description)
{
    printf("%s%s%s - %s\n", BOLD, name, RESET, description);
}

void printServerInstructions(void)
{
    printf("Available commands:\n");
    printCommand("send", "Send a message to one or all clients");
    printCommand("kick", "Disconnect a selected client");
    printCommand("connect", "Start the server");
    printCommand("disconnect", "Disconnect all clients and stop the server");
    printCommand("close", "Close the application");
}

void printClientInstructions(void)
{
    printf("Available commands:\n");
    printCommand("send", "Send a message to the server");
    printCommand("connect", "Connect to the server");
    printCommand("disconnect", "Disconnect from the server");
    printCommand("close", "Close the application");
}

bool isCommand(enum Command command, char *input)
{
    if (command == START_SERVER)
    {
        return strcmp(input, "start server") == 0;
    }
    else if (command == START_CLIENT)
    {
        return strcmp(input, "start client") == 0;
    }
    else if (command == SEND)
    {
        return strcmp(input, "send") == 0;
    }
    else if (command == CLOSE)
    {
        return strcmp(input, "close") == 0;
    }
    else if (command == CONNECT)
    {
        return strcmp(input, "connect") == 0;
    }
    else if (command == DISCONNECT)
    {
        return strcmp(input, "disconnect") == 0;
    }
    else if (command == KICK)
    {
        return strcmp(input, "kick") == 0;
    }
    else if (command == SERVER)
    {
        return strcmp(input, "server") == 0;
    }
    else if (command == CLIENT)
    {
        return strcmp(input, "client") == 0;
    }
    return false;
}

void trimNewline(char *str)
{
    str[strcspn(str, "\n")] = '\0';
}

int readConfig(int argc, char **argv, enum Mode *mode, int *port, int *maxClients)
{
    if (argc < 2)
    {
        printf("No config was provided!\n");
        return -1;
    }
    char *modeStr = argv[1];
    if (isCommand(SERVER, modeStr))
    {
        *mode = MODE_SERVER;
    }
    else if (isCommand(CLIENT, modeStr))
    {
        *mode = MODE_CLIENT;
    }
    else
    {
        printf("Unkown mode!\n");
        return -1;
    }
    if (argc >= 3)
    {
        *port = atoi(argv[2]);
    }
    if (argc >= 4)
    {
        *maxClients = atoi(argv[3]);
    }
    return 0;
}
