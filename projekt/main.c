#include<stdbool.h>
#include<stdio.h>
#include <signal.h> 

#define BOLD  "\033[1m"
#define RESET "\033[0m"

volatile sig_atomic_t running = 1;

enum MessageType {
    MESSAGE = 0x00,
    CLIENT_HELLO = 0x01,
    SERVER_HELLO = 0x02,
    END_SESSION = 0x03,
};

void stop(int sig) {(void)sig; running = 0; }

void printNotImplemented(const char* func) {
    printf("Func %s%s%s not implemented yet!\n", BOLD, func, RESET);
}

int startServer() {
    printNotImplemented(__func__);
    return 0;
}

int closeServer() {
    printNotImplemented(__func__);
    return 0;
}

int startClient(unsigned int p, unsigned int g) {
    (void) p;
    (void) g;
    printNotImplemented(__func__);
    return 0;
}

int closeClient() {
    printNotImplemented(__func__);
    return 0;
}

int connectTo(char* ip, char* port) {
    (void)ip;
    (void)port;
    return 0;
}

int sendMessage(enum MessageType messageType, char* message, int messageLength) {
    (void) messageType;
    (void) message;
    (void) messageLength;
    printNotImplemented(__func__);
    return 0;
}

int main(int argc, char **argv){
    (void)argc;
    (void)argv;

    signal(SIGINT, stop);

    while (running)
    {
    }
    printf("\n");
    startServer();
    startClient(0, 0);
    sendMessage(MESSAGE, "ala ma kota", 11);
    printf("End!\n");
    
    return 0;
}