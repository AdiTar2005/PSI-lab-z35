#pragma once
#include <inttypes.h>

#define HEADER_SIZE 5
#define MESSAGE_BUFFER_SIZE 1024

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

struct MessageBuffer
{
    unsigned char data[MESSAGE_BUFFER_SIZE];
    uint32_t received;
};

enum ReceiveResult
{
    RECEIVE_COMPLETE,
    RECEIVE_INCOMPLETE,
    RECEIVE_CLOSED,
};

int sendMessage(int fd, void *data, int dataLength);
void *encodeMessage(enum MessageType messageType, char *message, int messageLength);
int decodeMessage(int fd, enum MessageType *type, char *message, uint32_t *messageSize);
enum ReceiveResult receiveMessage(int fd, struct MessageBuffer *buffer);
