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

void printInstructions(void)
{
    printf("Available commands:\n");
    printf("%ssend%s - Send a message\n", BOLD, RESET);
    printf("%sconnect%s - Connect to the server\n", BOLD, RESET);
    printf("%sdisconnect%s - Disconnect from the server\n", BOLD, RESET);
    printf("%skick%s - Disconnect a selected client (server only)\n", BOLD, RESET);
    printf("%sclose%s - Close the application\n", BOLD, RESET);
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
