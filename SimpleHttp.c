/*
 * Opens a HTTP server that immediately responds
 * to requests with a fixed message.
 */
#include <stdlib.h>
#include <unistd.h>
#include "CommonHttp.h"

extern int setup_ip_socket(unsigned short port);
static void send_response(int socket);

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
		send_response(clientSock);

		close(clientSock);
	}

	// Should never reach this
	close(listenSock);
	return 0;
}

/*
 * Send a HTTP response through the socket
 * HTTP/1.0 200 OK
 * Content-Length: RETURN_MSG_LEN
 *
 * RETURN_MESSAGE
 */
static void send_response(int socket) {
	send(socket, HTTP_RESPONSE, HTTP_RESP_LEN, 0);
}
