#include "msg_shared_func.h"
int message_queue_open(){
	//key_t queue_token = ftok("/etc/yeastar_sms_to_message/token.gen", 1); if (queue_token == -1) { perror("Error generate queue_token"); return 1; }
	//int mqid = message_queue_open(queue_token);
	//int mqid = msgget(queue_token, 0);
	int mqid = msgget(MSGTOK, 0);
	if (mqid == -1 ){ 
		if (errno == ENOENT){ 
			printf("INFO:Message queue does not exists. Going to create"); 
			mqid = msgget(MSGTOK, IPC_CREAT|IPC_EXCL | 0666);
		}
	} 
	if (mqid == -1 ) perror("Error: Open or Create message queue got error");
	return mqid;
}
