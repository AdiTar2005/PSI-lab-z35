#include "protocol.h"
#include <stdio.h>
#include <sys/socket.h>
#include <malloc.h>
#include <netinet/in.h>
#include <string.h>

int sendMessage(int fd, void *data, int dataLength)
{
    int totalLenghtSent = 0;
    while (totalLenghtSent < dataLength)
    {
        ssize_t n = send(fd, data + totalLenghtSent, dataLength - totalLenghtSent,
                         MSG_NOSIGNAL);
        if (n == -1)
        {
            perror("send");
            return -1;
        }
        totalLenghtSent += n;
    }
    return 0;
}

void *encodeMessage(enum MessageType messageType,
                    char *message, int messageLength)
{
    const int totalLength = 5 + messageLength;
    unsigned char *data = malloc(sizeof *data * totalLength);
    if (data == NULL)
    {
        perror("malloc");
        return NULL;
    }

    uint32_t netLength = htonl(messageLength);
    data[0] = messageType;
    memcpy(data + 1, &netLength, 4);
    memcpy(data + 5, message, messageLength);
    return data;
}

int decodeMessage(int fd, enum MessageType *type, char *message, uint32_t *messageSize)
{
    unsigned char buffer[1024];
    ssize_t n = recv(fd, buffer, sizeof buffer, 0);
    if (n < 5)
        return n;

    uint32_t netLength;
    memcpy(&netLength, buffer + 1, 4);
    *messageSize = ntohl(netLength);
    *type = buffer[0];
    memcpy(message, buffer + 5, n - 5);
    return n;
}
