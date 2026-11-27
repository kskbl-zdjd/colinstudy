#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<arpa/inet.h>
#include<string.h>
#include<time.h>
#include<sys/socket.h>
#include<errno.h>
#include<fcntl.h>
#include<signal.h>
#include<pthread.h>
#include<sys/wait.h>
#include<sys/select.h>
#define SERVER_IP "10.56.234.90"
#define SERVER_PORT 8080
#define BACK_LOG 128
int inet_init(char* ip,int port){
	int server_sock;
	if((server_sock=socket(AF_INET,SOCK_STREAM,0))==-1)
		perror("inet_init socket error");
	struct sockaddr_in server_addr;
	bzero(&server_addr,sizeof(server_addr));
	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(port);
	if(!ip)
		server_addr.sin_addr.s_addr=htonl(INADDR_ANY);
	else
		inet_pton(AF_INET,ip,&server_addr.sin_addr.s_addr);
	if((bind(server_sock,(struct sockaddr*)&server_addr,sizeof(server_addr)))==-1){
		perror("inet_server bind error");	
	}
	listen(server_sock,BACK_LOG);
	return server_sock;
}

int first_response(int sock,char* cip){
	char response[1500];
	bzero(response,sizeof(response));
	sprintf(response,"hi [%s] connect server success.\n",cip);
	send(sock,response,strlen(response),0);
	return 0;
}

