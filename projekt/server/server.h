#pragma once
#include "../protocol/protocol.h"
#include <poll.h>
#include <stdbool.h>

enum AcceptResult
{
    ACCEPT_OK = 0,
    ACCEPT_FAILED = -1,
    ACCEPT_SERVER_FULL = -2,
};

int startServer(int port, int *_customMaxClients);
int closeServer(void);
bool isServerRunning(void);
int getServerSocket(void);
struct pollfd *getServerFds(void);
int getFdsSize(void);
bool anyClientsConnected(void);
int getClientId(int fdIndex);
int getClientIndex(int clientId);
enum AcceptResult acceptClient(void);
void handleClients(void);
int kickClient(int fdIndex);
int sendServerMessage(int toFdIndex, enum MessageType messageType,
                      char *message, int messageLength);
