#pragma once
#include "../protocol/protocol.h"
#include <poll.h>
#include <stdbool.h>

int startServer(int *port);
int closeServer(void);
bool isServerRunning(void);
int getServerSocket(void);
struct pollfd *getServerFds(void);
int getFdsSize(void);
int getClientId(int fdIndex);
int getClientIndex(int clientId);
int acceptClient(void);
void handleClients(void);
int sendServerMessage(int toFdIndex, enum MessageType messageType,
                      char *message, int messageLength);
