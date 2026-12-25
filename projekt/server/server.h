#pragma once
#include <stdbool.h>

int startServer(int *port);
int closeServer(void);
bool isServerRunning(void);