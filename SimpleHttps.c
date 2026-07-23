/*
 * Opens an HTTPS server that immediately responds
 * to requests with a fixed message.
 */
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include "CommonHttp.h"

extern int setup_ip_socket(unsigned short port);
static void *send_response(void *socket);

static const short DEFAULT_PORT = 443;
static SSL_CTX *ctx;

int main(int argc, char *argv[]) {
	unsigned short serverPort = (argc > 1) ? atoi(argv[1]) : DEFAULT_PORT;
	int listenSock = setup_ip_socket(serverPort);
	if (listenSock < 0)
		return -listenSock;

	SSL_library_init();
	SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();

	ctx = SSL_CTX_new(TLS_server_method());
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		return 1;
	}

	SSL_CTX_use_certificate_file(ctx, "ca_cert.pem", SSL_FILETYPE_PEM);
	SSL_CTX_use_PrivateKey_file(ctx, "ca_key.pem", SSL_FILETYPE_PEM);

	if (!SSL_CTX_check_private_key(ctx)) {
		// perror("[SERVER] Could not verify private key for SSL");
		ERR_print_errors_fp(stderr);
		return 1;
	}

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
* Send an HTTPS response through the socket
* HTTP/1.0 200 OK
* Content-Length: RETURN_MSG_LEN
*
* RETURN_MESSAGE
*/
static void *send_response(void *socket) {
	int sock = (ssize_t) socket;
	SSL *ssl = SSL_new(ctx);
	SSL_set_fd(ssl, sock);

	if (SSL_accept(ssl) <= 0) {
		ERR_print_errors_fp(stderr);
		SSL_free(ssl);
		close(sock);
		return NULL;
	}

	char buf;
	SSL_read(ssl, &buf, 1);

	SSL_write(ssl, HTTP_RESPONSE, HTTP_RESP_LEN);

	SSL_shutdown(ssl);
	SSL_free(ssl);
	close(sock);
	return NULL;
}
