#include<server.h>
void server_start(){
	int fd;
	int maxfd;
	int server_sock;
	int client_sock;
	int client_io_array[1000];
	time_t tp;
	char time_buff[1024];
	char cip[16];
	struct sockaddr_in client_addr;
	socklen_t addrlen;
	char response[1500];
	char* msg="please try again\n";
	int recvlen;
	fd_set set,oset;
	FD_ZERO(&set);
	int readynum;
	for(int i=0;i<1000;i++){
		client_io_array[i]=-1;
	}
	server_sock=inet_init(SERVER_IP,SERVER_PORT);
	fd=server_sock;
	FD_SET(server_sock,&set);
	printf("server (%s) start. Accepting...\n",SERVER_IP);
	while(1){
		oset=set;
		if(fd>maxfd)
			maxfd=fd;
		//监听
		if((readynum=select(maxfd+1,&oset,NULL,NULL,NULL))>0){
			//就绪判定
			for(int i=0;i<1000;i++){
				int sock=client_io_array[i];
				if(sock!=-1&&FD_ISSET(sock,&oset)){
					bzero(response,sizeof(response));
					if((recvlen=recv(sock,response,sizeof(response),MSG_DONTWAIT))>0){
						response[strlen(response)-1]='\0';
						if(strcmp(response,"time")==0){
							tp=time(NULL);
							bzero(time_buff,sizeof(time_buff));
							ctime_r(&tp,time_buff);
							send(sock,time_buff,strlen(time_buff),MSG_NOSIGNAL);
						}
						else
							send(sock,msg,strlen(msg),MSG_NOSIGNAL);

					}
					else if(recvlen==0){
						FD_CLR(sock,&set);
						client_io_array[i]=-1;
						printf("client:%d  closed\n",sock);
					}
					else{
						printf("recv failed\n");
					}
				}
			}

			if(FD_ISSET(server_sock,&oset)){
				addrlen=sizeof(client_addr);
				if((client_sock=accept(server_sock,(struct sockaddr*)&client_addr,&addrlen))>0){
					fd=client_sock;
					FD_SET(client_sock,&set);
					inet_ntop(AF_INET,&client_addr.sin_addr.s_addr,cip,16);
					first_response(client_sock,cip);
					//添加数组
					for(int i=0;i<1000;i++){
						if(client_io_array[i]==-1){
							client_io_array[i]=client_sock;
							break;
						}
					}
					printf("client %d  connect success cip:%s\n",client_sock,cip);
				}	
				if(client_sock==-1){
					perror("accept call failed");
					exit(0);
				}
			}
		}
	}

}
int main(){
	server_start();
}
