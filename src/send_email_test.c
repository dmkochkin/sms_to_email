#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <sys/msg.h>
#include <sys/ipc.h>

#include "msg_shared_func.h"
#include "send_email.h"

int main(int argc, char **argv){
	struct message gotMsg ;
	strcpy(gotMsg.emailAddr , "kochkdmi@dnkweb.uksouth.cloudapp.azure.com");
	strcpy(gotMsg.Sender , "+79530367790");
	strcpy(gotMsg.Recvtime , "2026-03-07 14:53:30");
	strcpy(gotMsg.Content , "email Content of body");

	int send_emailRes =  send_email( &gotMsg ) ;


	return 0;
}

