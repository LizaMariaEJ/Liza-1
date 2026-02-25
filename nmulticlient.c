#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#define SERVER_IP "127.0.0.1"
#define PORT 7000
#define BUFFER_SIZE 1024

void *receive_messages(void *socket_desc) {
    int sock = *(int *)socket_desc;
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while ((bytes_received = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("\nMessage received: %s\n", buffer);
        printf("You: ");
        fflush(stdout);
    }
    return NULL;
}

int main(int argc,char *argv[]) {
    int sock;
    char send_message[500];
    struct sockaddr_in server_addr;
    char message[BUFFER_SIZE];
    char client_name[100];
    strcpy(client_name,argv[1]);
    pthread_t receive_thread;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to chat server!\n");

    pthread_create(&receive_thread, NULL, (void *)receive_messages, &sock);
    pthread_detach(receive_thread);

    while (1) {
        printf("You: ");
        fgets(message, BUFFER_SIZE, stdin);
        strcpy(send_message,client_name);
        strcat(send_message,":");
        strcat(send_message,message);
        
        
        send(sock, send_message, strlen(send_message), 0);
        
    }

    close(sock);
    return 0;
}
