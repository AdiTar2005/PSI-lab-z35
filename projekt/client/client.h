#pragma once
#include "../protocol/protocol.h"
#include <poll.h>

#define CLIENT_FDS_SIZE 2

int connectToServer(int *PORT);
int disconnectFromServer(void);
int startClient(unsigned int p, unsigned int g, int *PORT);
int closeClient();
struct pollfd *getClientFds(void);
int handleServer(void);
int connectTo(char *ip, char *port);
int sendClientMessage(enum MessageType messageType, char *message,
                      int messageLength);
