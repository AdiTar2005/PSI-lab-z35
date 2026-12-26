#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "helper.h"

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
