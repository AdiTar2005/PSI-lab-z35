#include "protocol.h"
#include <sys/socket.h>

int sendMessage(int fd, enum MessageType messageType, char *message, int messageLength)
{
    int totalLenghtSent = 0;
    while (totalLenghtSent < messageLength)
    {
        ssize_t n = send(fd, message + totalLenghtSent, messageLength - totalLenghtSent, MSG_NOSIGNAL);
        if (n == -1)
        {
            perror("send");
            return -1;
        }
        totalLenghtSent += n;
    }
    return 0;
}
