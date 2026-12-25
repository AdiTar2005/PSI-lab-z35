#include "server.h"
#include "../helper/helper.h"
#include <sys/socket.h>
#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include<string.h>

#define SERVER_PORT 8080
#define LISTEN_QUEUE_SIZE 256

int startServer()
{
    int socketDescriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (socketDescriptor == -1) {
        perror("socket");
        return -1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SERVER_PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    
    if (bind(socketDescriptor, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        close(socketDescriptor);
        return -1;
    }

    if (listen(socketDescriptor, LISTEN_QUEUE_SIZE) == -1){
        perror("listen");
        close(socketDescriptor);
        return -1;
    }




    printNotImplemented(__func__);
    return 0;
}

int closeServer()
{
    printNotImplemented(__func__);
    return 0;
}
