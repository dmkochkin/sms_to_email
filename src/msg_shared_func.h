#include <errno.h>
#include <sys/msg.h>
#include <stdio.h>

#define MSGSZ 700
#define MSGTOK 16791566
int message_queue_open();

struct msgbuf {
    long mtype ; 
    char BufferMsg[MSGSZ + 1]; // buffer for one message from queue 
};
