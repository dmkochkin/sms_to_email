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
#include "config_init.h"

int main(int argc, char **argv){

	char configs[CONFIG_NUM][CONFIG_LENMAX];
        const char *parameter_name[CONFIG_NUM] = {
        "ipaddr", // parameter name in case full. The short is first symbol default 192.168.5.150
        "port",
        "from",
        "to",
        "user",
        "secret"};

        if(config_init(argc, argv, CONFIG_NUM, configs, parameter_name ) ) { printf("Error:Unable to get configuration. Exit 1\n"); return 1; }

    if(configs[0][0] == 0) strcpy(configs[0],"192.168.5.150"); // in case parameter is empty set default 192.168.5.150
    if(configs[1][0] == 0) strcpy(configs[1],"5038");
    if(configs[2][0] == 0) strcpy(configs[2],"root@my.email.domain.com");
    if(configs[3][0] == 0) strcpy(configs[3],"myemail@my.email.domain.com");
    if(configs[4][0] == 0) strcpy(configs[4],"user");
    if(configs[5][0] == 0) strcpy(configs[5],"secret");
    for (int i = 0; i < CONFIG_NUM; i++) { printf("Configuration parameter  %d:'%s' =  '%s'\n", i, parameter_name[i]  ,  configs[i]); }
    
	struct msgbuf queueMsg ;
	queueMsg.mtype = 111 ; 
	
	char msgPrefix[strlen(configs[2]) + strlen(configs[3]) +30 ]; 
	strcpy(msgPrefix,"emailFrom: "); strcat(msgPrefix ,configs[2] ); strcat(msgPrefix , "\r\n emailAddr: ");  strcat(msgPrefix , configs[3]); ; strcat(msgPrefix , "\r\n");
	size_t msgPrefixSize = strlen(msgPrefix);
	printf("DEBUG:prefix with lengtg = %zd\n" , msgPrefixSize );
	printf("DEBUG:prefix is:'%s'\n", msgPrefix);
	char *bufferRcv = queueMsg.BufferMsg + msgPrefixSize ; // get pointer to part of queueMsg.BufferMsg after prefix part
	size_t bufferRcvSize = MSGSZ - msgPrefixSize ; 

	strcpy(queueMsg.BufferMsg ,msgPrefix); // put permanent prefix for messages from that client instance



        int mqid = message_queue_open(); if(mqid < 0) { printf("Error:Message queue is not able to open. Exit"); return 2; }

	int Socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (Socket < 0) { perror("socket creation failed"); exit(EXIT_FAILURE); }
	struct sockaddr_in SockAddr;
	SockAddr.sin_family = AF_INET;
	char *incorrect_part ; 
	errno = 0;
	uint16_t port = strtoul(configs[1], &incorrect_part, 10);
	if (errno) { printf("ERROR: Incorrect port:'%s'. Must be 0-65535.Error code:'%s'", configs[1] , strerror(errno) ); return 1; }
	SockAddr.sin_port = htons(port);
	if (inet_pton(AF_INET, configs[0] , &(SockAddr.sin_addr)) <= 0) { perror("inet_pton failed"); return 1; }

        // Attempt to connect to SMS device port
	if (connect (Socket, (struct sockaddr *) &SockAddr , sizeof(SockAddr)) < 0) { 
		perror("connect failed"); // Use perror() to print the error message associated with errno 
		// fprintf(stderr, "Error code: %d, Message: %s\n", errno, strerror(errno));// Alternatively, use strerror() to get the string message 
		close(Socket); 
		exit(EXIT_FAILURE); 
	}
	
	char Buffer[200] = "Action: Login\r\nUsername: "; strcat(Buffer,configs[4]); strcat(Buffer,"\r\nSecret: "); strcat(Buffer,configs[5]); strcat(Buffer,"\r\n\r\n");
	// goolot3p\r\nSecret: QITqQdMNsy9fhN0\r\n\r\n";
	send(Socket , Buffer, sizeof(Buffer) , MSG_NOSIGNAL);

	ssize_t bytes_received;
	ssize_t lengthPrefixAndReceived;
	while(1){ 
		bytes_received = recv(Socket , bufferRcv , bufferRcvSize ,  0); 
		if (bytes_received > 0) { 
			lengthPrefixAndReceived = bytes_received + msgPrefixSize ;
			queueMsg.BufferMsg[lengthPrefixAndReceived] = 0; 
			printf("Received %zd bytes: '%s'\n", bytes_received, queueMsg.BufferMsg); 
			if (msgsnd(mqid, &queueMsg, lengthPrefixAndReceived , 0) == -1) { perror("msgsnd failed"); return 1; }

		} else if (bytes_received == 0) { printf("Server closed the connection.\\n"); 
		} else { perror("recv failed"); }
	}

	close(Socket);
	return 0;
}

