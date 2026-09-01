#include <stdio.h>
#include <sys/socket.h>
#include <poll.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(){
	int sock_fd = socket(AF_INET, SOCK_STREAM,0);
	struct sockaddr_in address ={
		AF_INET,
		htons(8080),
		0
		};

	// bind(sock_fd, &address, sizeof(address));

	// listen(sock_fd,10);
	
	 connect(sock_fd,(struct sockaddr *) &address,sizeof(address));

	// int client_fd = accept(sock_fd,0,0);
	
	 // stdin - 0
	struct pollfd fds[2] = {
		{
			0,
			POLLIN,
			0
		},
		{
			sock_fd,
			POLLIN,
			0
		}
	};
	for(;;){
	char buffer[256] = {0};

	poll(fds, 2, 50000);

	if(fds[0].revents & POLLIN){
		read(0, buffer, 255);
		send(sock_fd, buffer, 255, 0);
	} else if(fds[1].revents & POLLIN){
		recv(sock_fd, buffer, 255, 0);
		printf("%s\n",buffer);
	}
	}
	return 0;
}

