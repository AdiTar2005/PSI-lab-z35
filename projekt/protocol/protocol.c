#include "protocol.h"
#include <stdio.h>
#include <sys/socket.h>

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
