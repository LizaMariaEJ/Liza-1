#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<stdlib.h>
#include<unistd.h>
int main(){
	int k = 0;
	char buf[100];
	int sock_desc = socket(AF_INET,SOCK_STREAM,0);
	if(sock_desc == -1)
		printf("sock Error\n");
	struct sockaddr_in server;
	server.sin_family = AF_INET;
	server.sin_port = 2005;
	server.sin_addr.s_addr=inet_addr("127.0.0.1");
	k = connect(sock_desc,(struct sockaddr*)&server,sizeof(server));
	if(k == -1)
		printf("connect Error\n");
	fgets(buf,100,stdin);
	k=send(sock_desc,buf,100,0);
	if(k == -1)
		printf("send Error\n");
	close(sock_desc);
	return 0;
}
	
