#pragma once
#include <inttypes.h>

enum MessageType
{
    MESSAGE = 0x00,
    CLIENT_HELLO = 0x01,
    SERVER_HELLO = 0x02,
    END_SESSION = 0x03,
};

enum Mode
{
    MODE_SERVER,
    MODE_CLIENT
};

int sendMessage(int fd, void *data, int dataLength);
void *encodeMessage(enum MessageType messageType, char *message, int messageLength);
int decodeMessage(int fd, enum MessageType *type, char *message, uint32_t *messageSize);
