#pragma once
#include <poll.h>
#include "../protocol/protocol.h"

#define CLIENT_FDS_SIZE 2

int startClient(unsigned int p, unsigned int g, int *PORT);
int closeClient();
struct pollfd *getClientFds(void);
int handleServer(void);
int connectTo(char *ip, char *port);
int sendClientMessage(enum MessageType messageType, char *message, int messageLength);
