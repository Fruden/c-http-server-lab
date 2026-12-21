# Build a Tiny HTTP Server in C: A Beginner-Friendly Guide

This guide explains the small Linux server in this repository. The goal is not to build a production web server. The goal is to see what a framework normally hides: creating a socket, accepting a TCP connection, reading HTTP bytes, and writing an HTTP response.

## 1. The big picture: client, TCP, and HTTP

A browser, `curl`, or a mobile app is an HTTP **client**. It sends a request to a **server**, which sends a response back.

- **HTTP** defines the request and response format: methods, paths, headers, status codes, and message bodies.
- **TCP** provides a reliable, ordered stream of bytes between two endpoints.
- A **socket** is the operating-system interface a program uses to communicate over the network.

A useful analogy: HTTP is the language used in the conversation; TCP is the delivery service that carries the words; a socket is the endpoint the application uses to access that service.

## 2. The server lifecycle

The program follows this sequence:

```text
socket() -> setsockopt() -> bind() -> listen() -> accept()
                                              |
                               recv() until CRLF CRLF
                                              |
                                          send()
                                              |
                                           close()
```

### `socket()` — ask Linux for a network endpoint

```c
socket(AF_INET, SOCK_STREAM, 0);
```

- `AF_INET` selects IPv4 addresses.
- `SOCK_STREAM` requests a byte stream; with protocol `0`, Linux selects TCP for this address family and socket type.
- The return value is a **file descriptor**: a small integer that identifies the open socket inside this process. It is not the network port.

### `setsockopt()` — allow practical local restarts

The program enables `SO_REUSEADDR`. This can help with certain restart scenarios involving a recently used local address. It does not let the program take over a port owned by another active listener.

### `bind()` — choose the local address and port

The server binds to `127.0.0.1` and port `8080` by default.

- `127.0.0.1` is the IPv4 loopback address: this machine talking to itself.
- `8080` is a port number that identifies the local service endpoint.
- `htons()` converts a 16-bit port value to network byte order; `htonl()` does the equivalent for a 32-bit value.

Because the server binds to loopback, another computer or phone on the Wi-Fi network cannot reach it through this address. This is deliberate: the exercise stays local.

### `listen()` — mark the socket as a listener

`listen()` asks the kernel to queue incoming connection attempts for this socket. Its `backlog` argument is a request about the pending-connection queue; it is **not** a declaration that the program can serve only that many clients.

### `accept()` — take one client connection

`accept()` waits until a connection is available. On success it returns a **new connected socket descriptor**.

The two descriptors have different jobs:

- the listening socket waits for new connections;
- the accepted socket carries data to and from the connected client.

This project calls `accept()` once and closes the listening socket afterward. That is why the process serves one client and exits. The one-client behavior comes from the program's control flow, not from `listen(..., 1)` alone.

## 3. Reading the HTTP request

A simple request from `curl` looks like this:

```http
GET / HTTP/1.1\r\n
Host: 127.0.0.1:8080\r\n
User-Agent: curl\r\n
\r\n
```

The visible blank line at the end is the important part. HTTP/1.1 separates the header section from the message body with an empty line. On the wire, that boundary is the four-byte sequence `\r\n\r\n` (CR LF CR LF).

The server calls:

```c
recv(client_fd, buffer + used, 1, 0);
```

It deliberately reads one byte at a time so a beginner can see how the header terminator is found. This is inefficient: it makes one system call per byte. A real server normally reads larger chunks and maintains a parser that can cope with boundaries appearing anywhere in the TCP stream.

### TCP does not preserve HTTP message boundaries

TCP is a byte stream. One `recv()` call is not guaranteed to return one complete HTTP request. The request might arrive in several chunks, or several pieces of data might be available together. Applications must define and detect their own message boundaries.

The `\r\n\r\n` sequence ends the **headers**, not necessarily the entire request. A `POST` request can have a body after the headers. This sample does not read or interpret that body.

## 4. Sending the HTTP response

The server constructs a response like this:

```http
HTTP/1.1 200 OK\r\n
Content-Type: text/plain; charset=utf-8\r\n
Content-Length: 6\r\n
Connection: close\r\n
\r\n
hello
```

- `HTTP/1.1 200 OK` is the status line. `200` means the request succeeded.
- `Content-Type` says the body is plain text encoded as UTF-8.
- `Content-Length: 6` gives the number of bytes in the body only: `h`, `e`, `l`, `l`, `o`, and newline (`\n`).
- `Connection: close` tells the client the connection will be closed after the response.
- The empty line ends the response headers. The body follows it.

In C, a string literal also has a terminating zero byte (`\0`). That byte is useful to C programs but is not part of the HTTP body. The implementation uses `sizeof RESPONSE_BODY - 1` to exclude it.

### Why `send()` is in a loop

A successful `send()` may accept fewer bytes than requested. The program tracks how many bytes have been accepted and resumes from the unsent part. This is called handling a **partial write**.

The count passed to `send()` covers the full HTTP response (status line + headers + separator + body). `Content-Length`, by contrast, counts only the body. They are different lengths.

## 5. Build and run

Requirements: Linux or WSL, GCC/Clang, GNU Make, and `curl`.

```bash
make
./build/http-server
```

In a second terminal:

```bash
curl --noproxy '*' --http1.1 -i http://127.0.0.1:8080/
```

The program handles one client and exits. Restart it before sending another request. To use a different port:

```bash
./build/http-server 18080
curl --noproxy '*' --http1.1 -i http://127.0.0.1:18080/
```

Run the automated local check with:

```bash
make test
```

## 6. What this example does not do

This is a learning exercise, not a full HTTP implementation. It does not:

- validate the HTTP method, request target, HTTP version, `Host`, or other headers;
- read or process a request body;
- serve multiple clients or multiple requests on one connection;
- implement routing, static files, timeouts, TLS/HTTPS, or authentication;
- implement the complete HTTP/1.1 parsing rules.

It binds only to loopback and should remain local. Do not expose it to an untrusted network or use it for real users or sensitive data.

## 7. Experiments

1. Change `RESPONSE_BODY` to `"Salom, dunyo!\n"`. Rebuild and observe how `Content-Length` changes automatically.
2. Run the server on a different port using a command-line argument.
3. Start the server and send a request with `curl -v` to inspect the request and response.
4. Use `strace -e trace=network ./build/http-server` on Linux to observe socket-related system calls.
5. As a next project, add request-line parsing, then support a small set of paths. Add timeouts and robust request-body handling before attempting concurrency.

## Further reading

- Trish, [Build an HTTP Server in C on Linux With curl](https://devlogz.com/topics/networking/http-server-c/), Devlogz. The current repository is an original learning adaptation of the concepts, not a copy of the article.
- [RFC 9112 — HTTP/1.1](https://www.rfc-editor.org/rfc/rfc9112)
- Linux man-pages: [`socket(2)`](https://man7.org/linux/man-pages/man2/socket.2.html), [`bind(2)`](https://man7.org/linux/man-pages/man2/bind.2.html), [`listen(2)`](https://man7.org/linux/man-pages/man2/listen.2.html), [`accept(2)`](https://man7.org/linux/man-pages/man2/accept.2.html), [`recv(2)`](https://man7.org/linux/man-pages/man2/recv.2.html), [`send(2)`](https://man7.org/linux/man-pages/man2/send.2.html).
