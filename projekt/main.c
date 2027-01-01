#include "client/client.h"
#include "helper/helper.h"
#include "protocol/protocol.h"
#include "server/server.h"
#include <poll.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define INPUT_SIZE 256
#define DEFAULT_PORT 8080

volatile sig_atomic_t running = 1;

void stop(int sig)
{
    (void)sig;
    running = 0;
}

void setupSigintHandler()
{
    struct sigaction sa = {0};
    sa.sa_handler = stop;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
}

static void printPrompt(void)
{
    printf("--- WAITING FOR INPUT ---\n");
}

static void tryAcceptClient(void)
{
    switch (acceptClient())
    {
    case ACCEPT_OK:
        printf("--- [CLIENT %d] CONNECTED ---\n", getClientId(getFdsSize() - 1));
        break;
    case ACCEPT_SERVER_FULL:
        printf("Client rejected: server is full.\n");
        break;
    case ACCEPT_FAILED:
        perror("accept");
        break;
    }
}

static int readClientId(int *clientId)
{
    char input[INPUT_SIZE];
    for (int i = 2; i < getFdsSize(); i++)
    {
        printf("[%d] Client %d\n", getClientId(i), getClientId(i));
    }
    readInputWithoutNewline(input, INPUT_SIZE);
    if (sscanf(input, "%d", clientId) != 1)
    {
        printf("Invalid client number!\n");
        return -1;
    }
    return 0;
}

static int readMessage(char *message)
{
    printf("Contents: ");
    readInputWithoutNewline(message, INPUT_SIZE);
    if (strlen(message) == 0)
    {
        printf("No message was provided.\n");
        return -1;
    }
    return 0;
}

static void handleServerSend(void)
{
    if (!anyClientsConnected())
    {
        printf("No connected clients!\n");
        return;
    }
    printf("Send to:\n[0] All\n");

    int clientIdInput;
    if (readClientId(&clientIdInput) == -1)
    {
        return;
    }
    int clientIndex = (clientIdInput == 0) ? 0 : getClientIndex(clientIdInput);

    char message[INPUT_SIZE];
    if (readMessage(message) == -1)
    {
        return;
    }
    sendServerMessage(clientIndex, MESSAGE, message, strlen(message));
}

static void handleServerKick(void)
{
    if (!anyClientsConnected())
    {
        printf("No connected clients!\n");
        return;
    }
    printf("Kick:\n");

    int clientIdInput;
    if (readClientId(&clientIdInput) == -1)
    {
        return;
    }
    if (kickClient(getClientIndex(clientIdInput)) == 0)
    {
        printf("--- [CLIENT %d] KICKED ---\n", clientIdInput);
    }
}

static void handleServerConnect(int port, int *maxClients)
{
    if (startServer(port, maxClients) == 0)
    {
        printf("Server started.\n");
    }
}

static void handleServerDisconnect(void)
{
    if (closeServer() == 0)
    {
        printf("Server stopped.\n");
    }
}

static void handleClientSend(void)
{
    char message[INPUT_SIZE];
    if (readMessage(message) == -1)
    {
        return;
    }
    sendClientMessage(MESSAGE, message, strlen(message));
}

static void handleClientDisconnect(void)
{
    if (disconnectFromServer() == 0)
    {
        printf("Disconnected from server.\n");
    }
}

static bool handleServerCommand(char *input, int port, int *maxClients)
{
    if (isCommand(SEND, input))
    {
        handleServerSend();
    }
    else if (isCommand(KICK, input))
    {
        handleServerKick();
    }
    else if (isCommand(CONNECT, input))
    {
        handleServerConnect(port, maxClients);
    }
    else if (isCommand(DISCONNECT, input))
    {
        handleServerDisconnect();
    }
    else if (isCommand(CLOSE, input))
    {
        closeServer();
        return false;
    }
    else
    {
        return true;
    }
    printPrompt();
    return true;
}

static bool handleClientCommand(char *input, int port)
{
    if (isCommand(SEND, input))
    {
        handleClientSend();
    }
    else if (isCommand(CONNECT, input))
    {
        connectToServer(port);
    }
    else if (isCommand(DISCONNECT, input))
    {
        handleClientDisconnect();
    }
    else if (isCommand(CLOSE, input))
    {
        closeClient();
        return false;
    }
    else
    {
        return true;
    }
    printPrompt();
    return true;
}

static int runServer(int port, int *maxClients)
{
    if (startServer(port, maxClients) == -1)
    {
        return 1;
    }
    printf("SERVER\n");
    printServerInstructions();
    printPrompt();

    struct pollfd *fds = getServerFds();
    char input[INPUT_SIZE];

    while (running)
    {
        if (poll(fds, getFdsSize(), -1) == -1)
            continue;

        handleClients();
        if (fds[1].revents & POLLIN)
            tryAcceptClient();

        if (!(fds[0].revents & (POLLIN | POLLHUP)))
            continue;
        if (fgets(input, INPUT_SIZE, stdin) == NULL)
            break;
        trimNewline(input);
        if (!handleServerCommand(input, port, maxClients))
            break;
    }
    return 0;
}

static int runClient(int port)
{
    if (startClient(19, 3, port) == -1)
    {
        return 1;
    }
    printf("CLIENT\n");
    printClientInstructions();
    printPrompt();

    struct pollfd *fds = getClientFds();
    char input[INPUT_SIZE];

    while (running)
    {
        if (poll(fds, CLIENT_FDS_SIZE, -1) == -1)
            continue;

        if (handleServer() == -1)
            break;

        if (!(fds[0].revents & (POLLIN | POLLHUP)))
            continue;
        if (fgets(input, INPUT_SIZE, stdin) == NULL)
            break;
        trimNewline(input);
        if (!handleClientCommand(input, port))
            break;
    }
    return 0;
}

int main(int argc, char **argv)
{
    int port = DEFAULT_PORT;
    int maxClients = 0;
    enum Mode mode;
    if (readConfig(argc, argv, &mode, &port, &maxClients) == -1)
    {
        return -1;
    }

    setupSigintHandler();

    int result;
    if (mode == MODE_SERVER)
    {
        result = runServer(port, (argc >= 4) ? &maxClients : NULL);
    }
    else
    {
        result = runClient(port);
    }

    if (result != 0)
    {
        return result;
    }

    printf("\n");
    printf("End!\n");
    return 0;
}
