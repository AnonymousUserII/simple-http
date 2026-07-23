CC=gcc
CFLAGS=-O3 -Wall -Werror

http: CommonHttp.h SimpleHttp.c
	$(CC) SimpleHttp.c $(CFLAGS) -o simple-http	

https: CommonHttp.h SimpleHttps.c
	$(CC) SimpleHttps.c $(CFLAGS) -o simple-https
