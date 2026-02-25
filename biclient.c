#include"sys/socket.h"
#include"netinet/in.h"
#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<stdlib.h>
int main()
{
	char buf[100];
	int k;
	int sock_desc;
	struct sockaddr_in client;
	sock_desc = socket(AF_INET, SOCK_STREAM, 0);
	if(sock_desc==-1)
		printf("Error in socket creation");
	client.sin_family=AF_INET;
	client.sin_addr.s_addr=inet_addr("127.0.0.1");
	client.sin_port=3003;
	
	k=connect(sock_desc,(struct sockaddr*)&client, sizeof(client));
	if(k==-1)
		printf("Error in connecting to server");
	printf("\nEnter data to be send:");
	fgets(buf,100,stdin);
	k=send(sock_desc,buf,100,0);
	
	k=recv(sock_desc,buf,100,0);
	if (k==-1)
		printf("error in receiving");
	printf("message got from server is : %s",buf);
	
	close(sock_desc);
	return 0;
}


/*OUTPUT

developera1@ccfl3-pc56:~/multi$ ./client

Enter data to be send:123
message got from server is : what
*/
