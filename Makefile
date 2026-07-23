CC=gcc
CFLAGS=-O3 -Wall -Werror

#OPENSSL_PREFIX=/opt/homebrew/opt/openssl@3

all: simple-http simple-https

clean:
	rm simple-http simple-https

simple-http: CommonHttp.h SimpleHttp.c
	$(CC) SimpleHttp.c $(CFLAGS) -o simple-http	

simple-https: CommonHttp.h SimpleHttps.c
	$(CC) SimpleHttps.c $(CFLAGS) -o simple-https \
		-lssl -lcrypto
		# -I$(OPENSSL_PREFIX)/include \
		# -L$(OPENSSL_PREFIX)/lib \
