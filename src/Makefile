all: client msg_sender send_email_test

client: config_init.c config_init.h client.c msg_shared_func.h msg_shared_func.c
	gcc -o client client.c config_init.c msg_shared_func.c

client_ggdb: client.c msg_shared_func.c
	gcc -ggdb -O0 -o client_ggdb client.c

msg_sender: msg_sender.c msg_shared_func.h msg_shared_func.c send_email.h send_email.c
	gcc -O0 -o msg_sender msg_sender.c msg_shared_func.c send_email.c

send_email_test: send_email_test.c msg_shared_func.h msg_shared_func.c send_email.h send_email.c
	gcc -O0 -o send_email_test send_email_test.c msg_shared_func.c send_email.c

