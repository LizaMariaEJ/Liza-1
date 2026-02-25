#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<stdlib.h>
#include<unistd.h>
int main(){
	char buf[100];
	int sock_desc = socket(AF_INET,SOCK_STREAM,0);
	if(sock_desc == -1)
		printf("Socket error\n");
	struct sockaddr_in server_addr;
	server_addr.sin_family=AF_INET;
	server_addr.sin_port=2005;
	server_addr.sin_addr.s_addr=INADDR_ANY;
	int k = bind(sock_desc,(struct sockaddr*)&server_addr,sizeof(server_addr));
	if(k == -1)
		printf("Bind error\n");
	k = listen(sock_desc,3);
	if(k == -1)
		printf("Listen error\n");
	struct sockaddr_in client_addr;
	socklen_t client_len;
	client_len = sizeof(client_addr);
	int client_sock_desc = accept(sock_desc,(struct sockaddr*)&client_addr,&client_len);
	if(client_sock_desc == -1)
		printf("Client socket error\n");
	int bytes_rec = recv(client_sock_desc,buf,100,0);
	if(bytes_rec == -1)
		printf("Recv error\n");
	printf("Message recieved : %s\n",buf);
	close(client_sock_desc);
	return 0;
}

