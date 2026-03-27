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

int send_email( const struct message * msgEmail){
        int Socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (Socket < 0) { perror("socket creation failed"); exit(EXIT_FAILURE); }
        struct sockaddr_in SockAddr;
        SockAddr.sin_family = AF_INET;
        SockAddr.sin_port = htons(25);
        const char* ip_address_str = "172.166.162.60";
        if (inet_pton(AF_INET, ip_address_str, &(SockAddr.sin_addr)) <= 0) { perror("inet_pton failed"); return 1; }
        // Attempt to connect to SMTP server
        if (connect (Socket, (struct sockaddr *) &SockAddr , sizeof(SockAddr)) < 0) {
                perror("connect failed"); // Use perror() to print the error message associated with errno 
                // fprintf(stderr, "Error code: %d, Message: %s\n", errno, strerror(errno));// Alternatively, use strerror() to get the string message 
                close(Socket);
                exit(EXIT_FAILURE);
        }

	ssize_t bytes_received; 
	int smtpResp = 0;
	char *domain;
	char BufferSMTP[MSGSZ + 1];
	int countAttempt = 0;
	int maxAttempt = 10;
	while (smtpResp != 220 && countAttempt++ < maxAttempt ){
                bytes_received = recv(Socket , BufferSMTP , MSGSZ ,  0);
                if (bytes_received > 0) {
			printf("'%s'===receive from socket OK ===\n",BufferSMTP);
                        BufferSMTP[3] = 0; // cut 3 digit responce string
			smtpResp = atoi(BufferSMTP); printf("recv from SMTP socket OK. Responce=%d Attempt %d of %d \n",smtpResp, countAttempt, maxAttempt);
                } else { printf("recv from SMTP socket failed. Return=%ld Attempt %d of %d \n",bytes_received, countAttempt, maxAttempt);}
	}
	if (smtpResp != 220) { close(Socket); return -1 ; }

	printf("SMTP ready\n");
	domain = strchr(msgEmail->emailAddr, '@');
	if (domain == NULL) { printf("ERROR:email address %s does not contain @ \n", msgEmail->emailAddr);
	} else {
		domain++ ; // move pointer to next symbol after @
	}

	maxAttempt = 3;
	while (smtpResp != 250 && countAttempt++ < maxAttempt ){
		strcpy(BufferSMTP,"HELO "); strcat(BufferSMTP,domain); strcat(BufferSMTP,"\r\n"); // HELO email_domain
	        printf("INFO:sending to SMTP:'%s'===\n", BufferSMTP );
		bytes_received = send(Socket , BufferSMTP, strlen(BufferSMTP) , MSG_NOSIGNAL);
		if (bytes_received <= 0) { printf("ErrOr:send to SMTP socket failed. Return code=%ld \n", bytes_received); close(Socket); return -2 ;}

                bytes_received = recv(Socket , BufferSMTP , MSGSZ ,  0);
                if (bytes_received > 0) {
			printf("'%s'===receive from socket OK ===\n",BufferSMTP);
                        BufferSMTP[3] = 0; // cut 3 digit responce string
			smtpResp = atoi(BufferSMTP); printf("recv from SMTP socket OK. Responce=%d Attempt %d of %d \n",smtpResp, countAttempt, maxAttempt);
                } else { printf("recv from SMTP socket failed. Return=%ld Attempt %d of %d \n",bytes_received, countAttempt, maxAttempt);}
	}
	if (smtpResp != 250) { close(Socket); return -1 ; }

	maxAttempt = 3; smtpResp =0 ; countAttempt=0;
	while (smtpResp != 250 && countAttempt++ < maxAttempt ){ 
		strcpy(BufferSMTP,"MAIL FROM: root@"); strcat(BufferSMTP,domain); strcat(BufferSMTP,"\r\n");// MAIL FROM: root@email_domain
	        printf("INFO:sending to SMTP:'%s'===\n", BufferSMTP );
	        bytes_received = send(Socket , BufferSMTP, strlen(BufferSMTP) , MSG_NOSIGNAL);
	        if (bytes_received <= 0) { printf("ErrOr:send to SMTP socket failed. Return code=%ld \n", bytes_received); close(Socket); return -2 ;}

                bytes_received = recv(Socket , BufferSMTP , MSGSZ ,  0);
                if (bytes_received > 0) {
			printf("'%s'===receive from socket OK ===\n",BufferSMTP);
                        BufferSMTP[3] = 0; // cut 3 digit responce string
			smtpResp = atoi(BufferSMTP); printf("recv from SMTP socket OK. Responce=%d Attempt %d of %d \n",smtpResp, countAttempt, maxAttempt);
                } else  { printf("recv from SMTP socket failed. Return=%ld Attempt %d of %d \n",bytes_received, countAttempt, maxAttempt); }
	}
	if (smtpResp != 250) { close(Socket); return -1 ; }

	maxAttempt = 3; smtpResp =0 ; countAttempt=0;
	while (smtpResp != 250 && countAttempt++ < maxAttempt ){ 
		strcpy(BufferSMTP,"RCPT TO:"); strcat(BufferSMTP,msgEmail->emailAddr); strcat(BufferSMTP,"\r\n");// RCPT TO: recipient@email_domain
	        printf("INFO:sending to SMTP:'%s'===\n", BufferSMTP );
		bytes_received = send(Socket , BufferSMTP, strlen(BufferSMTP) , MSG_NOSIGNAL); 
		if (bytes_received <= 0) { printf("ErrOr:send to SMTP socket failed. Return code=%ld \n", bytes_received); close(Socket); return -2 ;}

                bytes_received = recv(Socket , BufferSMTP , MSGSZ ,  0);
                if (bytes_received > 0) {
			printf("'%s'===receive from socket OK ===\n",BufferSMTP);
                        BufferSMTP[3] = 0; // cut 3 digit responce string
			smtpResp = atoi(BufferSMTP); printf("recv from SMTP socket OK. Responce=%d Attempt %d of %d \n",smtpResp, countAttempt, maxAttempt);
                } else  { printf("recv from SMTP socket failed. Return=%ld Attempt %d of %d \n",bytes_received, countAttempt, maxAttempt); }
	}
	if (smtpResp != 250) { close(Socket); return -1 ; }

	maxAttempt = 3; smtpResp =0 ; countAttempt=0;
	while (smtpResp != 354 && countAttempt++ < maxAttempt ){ 
		strcpy(BufferSMTP,"DATA"); strcat(BufferSMTP,"\r\n");// DATA 
	        printf("INFO:sending to SMTP:'%s'===\n", BufferSMTP );
		bytes_received = send(Socket , BufferSMTP, strlen(BufferSMTP) , MSG_NOSIGNAL); 
		if (bytes_received <= 0) { printf("ErrOr:send to SMTP socket failed. Return code=%ld \n", bytes_received); close(Socket); return -2 ;}

                bytes_received = recv(Socket , BufferSMTP , MSGSZ ,  0);
                if (bytes_received > 0) {
			printf("'%s'===receive from socket OK ===\n",BufferSMTP);
                        BufferSMTP[3] = 0; // cut 3 digit responce string
			smtpResp = atoi(BufferSMTP); printf("recv from SMTP socket OK. Responce=%d Attempt %d of %d \n",smtpResp, countAttempt, maxAttempt);
                } else  { printf("recv from SMTP socket failed. Return=%ld Attempt %d of %d \n",bytes_received, countAttempt, maxAttempt); }
	}
	if (smtpResp != 354) { close(Socket); return -1 ; }

	maxAttempt = 1; smtpResp =0 ; countAttempt=0;
	while (smtpResp != 250 && countAttempt++ < maxAttempt ){ 
		strcpy(BufferSMTP,"Subject:"); strcat(BufferSMTP,msgEmail->Recvtime); strcat(BufferSMTP," "); strcat(BufferSMTP,msgEmail->Content);// Subject: xxx
		strcat(BufferSMTP,"\r\n");
		strcat(BufferSMTP,msgEmail->Content);strcat(BufferSMTP,"\r\n");// BODY of message
		strcat(BufferSMTP,"."); strcat(BufferSMTP,"\r\n");// 1 dot in begin of empty string as finish message
	        printf("INFO:sending to SMTP:'%s'===\n", BufferSMTP );
		bytes_received = send(Socket , BufferSMTP, strlen(BufferSMTP) , MSG_NOSIGNAL); 
		if (bytes_received <= 0) { printf("ErrOr:send to SMTP socket failed. Return code=%ld \n", bytes_received); close(Socket); return -2 ;}

                bytes_received = recv(Socket , BufferSMTP , MSGSZ ,  0);
                if (bytes_received > 0) {
			printf("'%s'===receive from socket OK ===\n",BufferSMTP);
                        BufferSMTP[3] = 0; // cut 3 digit responce string
			smtpResp = atoi(BufferSMTP); printf("recv from SMTP socket OK. Responce=%d Attempt %d of %d \n",smtpResp, countAttempt, maxAttempt);
                } else  { printf("recv from SMTP socket failed. Return=%ld Attempt %d of %d \n",bytes_received, countAttempt, maxAttempt); }
	}
	if (smtpResp != 250) { close(Socket); return -1 ; }


        close(Socket); return 0;
}
