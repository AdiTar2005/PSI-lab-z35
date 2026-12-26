#pragma once
#include <stdbool.h>
#include <poll.h>

int startServer(int *port);
int closeServer(void);
bool isServerRunning(void);
int getServerSocket(void);
struct pollfd *getFds(void);
int getFdsSize(void);
int acceptClient(void);
void handleClients(void);
