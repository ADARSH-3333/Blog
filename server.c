#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include "router.h"


#define PORT 8080
#define BUFFER_SIZE 1024

int main(){
	int server_socket, client_socket,bytes_sent;
	struct sockaddr_in server_addr, client_addr;
	socklen_t client_len;
	char buffer[BUFFER_SIZE];
	char response[BUFFER_SIZE];
	char method[16];
	char path[256];


//creating socket
	server_socket = socket(AF_INET, SOCK_STREAM, 0);
	if(server_socket < 0){
		printf("error!!!!!!!!");
		return 1;
	}else{
		printf("socket created successfully..................\n");
	}


// configuring server address structure
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = INADDR_ANY;
	server_addr.sin_port = htons(PORT);

	
//binding socket
	if(bind(server_socket,(struct sockaddr*)&server_addr, sizeof(server_addr))<0){
		printf("error!!!!!!!!!!!!!\n");
		close(server_socket);
		return 1;
	}else{
		printf("socket bound to port 8080\n");
	}

	if(listen(server_socket, 10)<0){
		printf("error!!!!!!!!!!!!\n");
		close(server_socket);
		return 1;
	}else{
		printf("server starting on http://localhost:8080\nOpen your browser and go to : http://localhost:8080\n");
	}


	while(1){
		client_len = sizeof(client_addr);
		printf("waiting for connection. . . . \n");
		client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_len);
		if(client_socket<0){
			printf("error!!!!!!!!!\n");
			continue;
		}else{
			printf("Client connected\n");
		}

//Reading http request
		memset(buffer,0,BUFFER_SIZE);
		int bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
		if(bytes_read >0){
			printf("Request received\n");
			printf("%s", buffer);
			printf("request ended");
		};
//char *response = 
//			"HTTP/1.1 200 OK\r\n"
//			"Content-Type: text/html\r\n"
//			"Connection: close\r\n"
//			"\r\n"
//			"<html>"
//			"<head><title>My blog server</title></head>"
//			"<body>
//			"<h1> Hello from the server!!!</h1>"
//			"<p> This is my first web server</p>"
//			"</body>"
//			"</html>";
//		bytes_sent = write (client_socket, response, strlen(response));
//		printf("Response sent: %d bytes\n",bytes_sent);

//Parse the HTTP request
		parse_request_line(buffer, method, path);
		printf("Requested: %s %s",method,path);

//Route request
		route_request(path, response);

//response send
                bytes_sent = write (client_socket, response, strlen(response));
                printf("Response sent: %d bytes\n",bytes_sent);



//closing client connection
		close(client_socket);
		printf("Connection closed\n\n\n");
	}close(server_socket);
	return 0;
}

