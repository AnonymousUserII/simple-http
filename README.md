# Simple HTTP Server
Just a server that aims to be as simple as possible.
Features:
* Accepts TCP connections on a given port (first cmd arg, or default standard HTTP/S ports)
* Returns a fixed HTTP message
* ...and that's about it.

## Building
The build command is ```make simple-http```
or, if you can build both, simply ```make```

## Building the HTTPS server
This requires two files `ca_cert.pem` and `ca_key.pem`.
If you know what these are, you can make or provide them.

Building requires OpenSSL to be installed on your system for `<openssl/ssl.h>` and `<openssl/err.h>`.
For macOS, the compiler flags need link directories.
Uncomment the commented lines, and set `OPENSSL_PREFIX` to the results of `brew --prefix openssl`,
or wherever OpenSSL is installed.
