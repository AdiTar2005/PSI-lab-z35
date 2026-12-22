#pragma once

enum MessageType
{
    MESSAGE = 0x00,
    CLIENT_HELLO = 0x01,
    SERVER_HELLO = 0x02,
    END_SESSION = 0x03,
};

int sendMessage(enum MessageType messageType, char *message, int messageLength);
