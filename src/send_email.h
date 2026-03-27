struct message {
        char emailFrom[260];
        char emailAddr[260];
        char Sender[20];
        char Recvtime[20];
        char Content[200];
};

int send_email( const struct message * msgEmail);
