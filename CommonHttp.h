#ifndef COMMONHTTP_H
#define COMMONHTTP_H

#include <arpa/inet.h>
#include <stdio.h>

#define RESP_MESSAGE	"Welcome to my corner of the internet. :)\n";
#define RESP_MSG_LEN	"41"

const short HTTP_QUEUE_SIZE = 10;
const char HTTP_RESPONSE[] =
	"HTTP/1.0 200 OK\r\n"
	"Content-Length: " RESP_MSG_LEN "\r\n"
	"\r\n"
	RESP_MESSAGE;
const size_t HTTP_RESP_LEN = sizeof(HTTP_RESPONSE) - 1;

/*
 * Forms an IP socket and returns it.
 * Return value negative on failure.
 */
int setup_ip_socket(unsigned short port) {
	struct sockaddr_in serverAddr = {0};
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_addr.s_addr = INADDR_ANY;
	serverAddr.sin_port = htons(port);

	int listenSock = socket(AF_INET, SOCK_STREAM, 0);
	if (listenSock < 0) {
		perror("[SOCKET] Could not create listening socket");
		return -1;
	}

	int bindStatus = bind(
			listenSock,
			(struct sockaddr *) &serverAddr,
			sizeof(serverAddr));
	if (bindStatus < 0) {
		fprintf(stderr, "[SOCKET] Could not bind socket on port %d: ", port);
		perror("");
		return -1;
	}

	int listenStatus = listen(listenSock, HTTP_QUEUE_SIZE);
	if (listenStatus < 0) {
		perror("[SOCKET] Could not open socket for listening");
		return -1;
	}

	return listenSock;
}

#endif /* COMMONHTTP_H */
