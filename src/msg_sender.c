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

#include "send_email.h"
#include "msg_shared_func.h"

//int decodeSMS (char * rowMSG, 
int extractByPattern (const char * rowString, const char * pattern, char * result, const int prefixLength ){
	char *beginResult;
	char *found_r;
	beginResult = strstr(rowString, pattern);
	if (beginResult != NULL) {
		beginResult = beginResult + strlen(pattern) + prefixLength; // exclude pattern from result
		found_r = strchr(beginResult, '\r');
		if (found_r != NULL) { 
			int idx = found_r - beginResult ;
			strncpy(result, beginResult, found_r - beginResult);
			result[idx] = 0 ; // add string termination
			printf("The result string '%s'.\n", result); 
		} else { printf("The character '\\r' was not found in the string '%s'.\n", beginResult); return -1; }
	} else { printf("The substring '%s; was not foundi in '%s'.\n", pattern, rowString ); return -2; }

	return 0 ;
}
/*
struct message {
        char emailFrom[260];
        char emailAddr[260];
        char Sender[20];
        char Recvtime[20];
        char Content[200];
};
*/

#define emailFromPattern "emailFrom:"
#define emailAddrPattern "emailAddr:"
#define SenderPattern "Sender:"
#define RecvtimePattern "Recvtime:"
#define ContentPattern "Content:"

int message_to_email(const struct msgbuf *queueMsg ){
	struct message emailMsg ; 
	char emailFromBuf[260]; 
	int extractByPatternRes = extractByPattern(queueMsg->BufferMsg,SenderPattern,emailMsg.Sender,1) ;
	if( extractByPatternRes )  return extractByPatternRes; // There is no 'Sender:' field in message then it's not email
	extractByPatternRes = extractByPattern(queueMsg->BufferMsg, emailFromPattern ,emailMsg.emailFrom,1) ;
	char *domain = strchr(emailMsg.emailFrom, '@');
	if (domain == NULL) { printf("ERROR:email from address %s does not contain '@'. Can't use Sender: field in the address. \n", emailMsg.emailFrom); 
	} else {
		size_t lengthNameEmail = domain - emailMsg.emailFrom ;
		
		strncpy(emailFromBuf, emailMsg.emailFrom, lengthNameEmail ) ; emailFromBuf[lengthNameEmail] = 0; 
		if ( strcmp(emailFromBuf,"Sender") == 0 ) { strcpy(emailFromBuf, emailMsg.Sender); strcat(emailFromBuf, domain) ; strcpy(emailMsg.emailFrom , emailFromBuf); } // in case local part of email is sender replace it to value of 'Sender:' field
	}
	extractByPatternRes = extractByPattern(queueMsg->BufferMsg, emailAddrPattern ,emailMsg.emailAddr ,1) ;
	extractByPatternRes = extractByPattern(queueMsg->BufferMsg, RecvtimePattern ,emailMsg.Recvtime ,1) ;
	extractByPatternRes = extractByPattern(queueMsg->BufferMsg, ContentPattern ,emailMsg.Content , 1) ;
	char *positionReplace = emailMsg.Content; while ((positionReplace = strchr(positionReplace, '+')) != NULL) 
	{ 
		printf("DEBUG:Found + in position %ld \n",positionReplace - emailMsg.Content);
		*positionReplace = ' '; positionReplace++ ;
		printf("DEBUG:Next part of string is '%s' \n" ,positionReplace);
	} // replace '+' to space.

	printf("INFO:emailFrom is '%s'\n", emailMsg.emailFrom );
	printf("INFO:emailAddr is '%s'\n", emailMsg.emailAddr );
	printf("INFO:Sender is '%s'\n", emailMsg.Sender );
	printf("INFO:Recvtime is '%s'\n", emailMsg.Recvtime );
	printf("INFO:Content is '%s'\n", emailMsg.Content );

	int send_emailRes =  send_email( &emailMsg ) ;

	return 0;
};

int main(int argc, char **argv){
	struct msgbuf queueMsg ;
	int mqid = message_queue_open(); if(mqid < 0) { printf("Error:Message queue is not able to open. Exit"); return 2; }

	ssize_t bytes_received;
	while(1){ 
		bytes_received =  msgrcv(mqid, &queueMsg, MSGSZ, 0, 0);
		if (bytes_received > 0) { 
			queueMsg.BufferMsg[bytes_received] = 0; // add terminating zero to byte after last received
			printf("INFO: Received from queue %zd bytes from queue type %ld : '%s'\n", bytes_received, queueMsg.mtype, queueMsg.BufferMsg); 
			if (message_to_email(&queueMsg) ) printf("ERROR:Can't convert received message to email\n");
			
		} else if (bytes_received == 0) { printf("INFO:Received empty message from queue.\\n"); 
		} else { perror("Received from queue failed"); }
	}

	return 0;
}

