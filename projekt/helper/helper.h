#pragma once
#include "../protocol/protocol.h"
#include <stdbool.h>

#define BOLD "\033[1m"
#define RESET "\033[0m"

enum Command
{
    START_SERVER,
    START_CLIENT,
    CLOSE,
    SEND,
    CONNECT,
    DISCONNECT,
    KICK,
    SERVER,
    CLIENT,
};

void printNotImplemented(const char *func);
void readInputWithoutNewline(char *input, int inputSize);
bool isCommand(enum Command command, char *input);
void printServerInstructions(void);
void printClientInstructions(void);
void trimNewline(char *str);
int readConfig(int argc, char **argv, enum Mode *mode, int *port, int *maxClients);
