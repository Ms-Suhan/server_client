// #include "../socketutil.h"
#include <stdbool.h>
#include <unistd.h>
#include <pthread.h>
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
// #include <malloc.h>
#include <stdlib.h>
#include <stdlib.h>


int createIpv4Socket(){
    return socket(AF_INET, SOCK_STREAM, 0);
}

struct sockaddr_in * createIpv4Address(char *ip, int port){
    struct sockaddr_in *address = malloc(sizeof(struct sockaddr_in));

    address->sin_family = AF_INET;
    address->sin_port = htons(port);
    
    if(strlen(ip) == 0){
        address->sin_addr.s_addr = INADDR_ANY;
    }else{
        inet_pton(AF_INET, ip, &address->sin_addr.s_addr);
    }

    return address;
}

void *startListeningAndPrintDataOnNewThread(void* arg);

void *printReceivedData(void* arg);


    char username[50];


int main(){
    int clientSocketFD = createIpv4Socket();

    struct sockaddr_in *serverAddress = createIpv4Address("13.234.194.68",2000);

    int result = connect(clientSocketFD, (struct sockaddr *)serverAddress, sizeof(*serverAddress));

    if(result == 0){
        printf("Connection Successfull !!\n");
    }else{
        printf("Connection Declined!!\n");
        return 0;
    }

    printf("Enter your username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;  
    send(clientSocketFD, username, strlen(username), 0);
    // printf("Enter your name : ");
    // scanf("%s",&name);

    char *line = NULL;
    size_t lineSize =  0;
    printf("> ");


    startListeningAndPrintDataOnNewThread(&clientSocketFD);


    while(true){

        ssize_t charCount = getline(&line,&lineSize, stdin);
        // printf("Sent %zd bytes\n", charCount);
        // perror("send");

        if(charCount > 0){
            if(strcmp(line, "exit\n") == 0){
                break;
            }
            // ssize_t amountWasSent =  send(clientSocketFD,line,charCount,0);
            
        }
        if (charCount > 0) {
    if (strcmp(line, "exit\n") == 0) {
        break;
    }

    // --- Ensure message ends with newline ---
    if (line[charCount - 1] != '\n') {
        strcat(line, "\n");
    }

    send(clientSocketFD, line, strlen(line), 0);
}

    }


    close(clientSocketFD);
   
    return 0;
}


void *startListeningAndPrintDataOnNewThread(void* arg){

    pthread_t id;
    int *clientSocketPtr = malloc(sizeof(int));
    *clientSocketPtr = *(int *)arg;
    pthread_create(&id, NULL, printReceivedData, clientSocketPtr);

}

void *printReceivedData(void* arg){
    int clientSocketFD = *(int *)arg;
     char buffer[1024];
    while(true){
         
        ssize_t charCount =  recv(clientSocketFD,buffer, 1024, 0);
        // printf("recv returned %zd \n",charCount);
        // perror("recv");

        if(charCount < 0){
            usleep(10000);
            continue;
        }

        if(charCount > 0){
            buffer[charCount] = 0;
            // printf("Client: %s ",buffer);
            printf("\r%s\n>",buffer);
            fflush(stdout);

        }

        usleep(1000);
    }
       
}
