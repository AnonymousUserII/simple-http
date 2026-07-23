/*
 * Opens an HTTP server that immediately responds
 * to requests with a fixed message.
 */
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include "CommonHttp.h"

extern int setup_ip_socket(unsigned short port);
static void *send_response(void *castedSocket);

static const short DEFAULT_PORT = 80;

int main(int argc, char *argv[]) {
	unsigned short serverPort = (argc > 1) ? atoi(argv[1]) : DEFAULT_PORT;
	int listenSock = setup_ip_socket(serverPort);
	if (listenSock < 0)
		return -listenSock;

	struct sockaddr_in clientAddr;
	socklen_t clientAddrLen = sizeof(clientAddr);
	printf("[SERVER] Listening for requests on port %d\n", serverPort);
	
	while (1) {
		int clientSock = accept(
				listenSock,
				(struct sockaddr *) &clientAddr,
				&clientAddrLen);
		if (clientSock < 0) {
			perror("[SERVER] Could not open socket to accept client");
			return 1;
		}

		printf(
				"[SERVER] Responding to %s:%d\n",
				inet_ntoa(clientAddr.sin_addr),
				clientAddr.sin_port);
		pthread_t thread;
		void *castedSock = (void *)(ssize_t) clientSock;
		pthread_create(&thread, NULL, send_response, castedSock);
	}

	// Should never reach this
	close(listenSock);
	return 0;
}

/*
 * Send an HTTP response through the socket
 * HTTP/1.0 200 OK
 * Content-Length: RETURN_MSG_LEN
 *
 * RETURN_MESSAGE
 */
static void *send_response(void *castedSocket) {
	int socket = (ssize_t) castedSocket;
	send(socket, HTTP_RESPONSE, HTTP_RESP_LEN, 0);
	close(socket);
	return NULL;
}
