# C HTTP Server Lab

**Learn how a tiny HTTP/1.1 server works on Linux — from `socket()` to `send()`.**

[English guide](docs/en/guide.md) · [O‘zbekcha qo‘llanma](docs/uz/guide.md) · [Руководство на русском](docs/ru/guide.md)

![Platform](https://img.shields.io/badge/platform-Linux-lightgrey) ![Language](https://img.shields.io/badge/language-C11-blue) ![License](https://img.shields.io/badge/license-MIT-green) ![Status](https://img.shields.io/badge/project-educational-orange)

This repository is a hands-on learning lab. It contains a small C program that binds to `127.0.0.1`, accepts **one** TCP client, reads through the end of the HTTP headers, and sends a fixed `200 OK` response with the body `hello\n`.

It is intentionally small so that the networking steps are visible. **It is not a production HTTP server and must not be exposed to the public internet.**

## What you will learn

- What a socket and file descriptor are.
- Why a server uses `socket()`, `bind()`, `listen()`, and `accept()`.
- How `recv()` reads a TCP byte stream.
- Why `\r\n\r\n` marks the end of HTTP headers.
- Why `send()` may need to be called more than once.
- Why HTTP `Content-Length` counts the body, not the whole response.

## Quick start

Requirements: Linux (or WSL), a C compiler such as GCC/Clang, GNU Make, and `curl`.

```bash
git clone https://github.com/<YOUR-USERNAME>/c-http-server-lab.git
cd c-http-server-lab
make
./build/http-server
```

The server listens on `127.0.0.1:8080` by default. In a second terminal:

```bash
curl --noproxy '*' --http1.1 -i http://127.0.0.1:8080/
```

Expected response:

```http
HTTP/1.1 200 OK
Content-Type: text/plain; charset=utf-8
Content-Length: 6
Connection: close

hello
```

The process exits after serving one client. Start it again before another request. You can choose another port by passing it as an argument, for example `./build/http-server 18080`.

## Build and test

```bash
make clean all
make test
```

The smoke test starts the server on a local test port, makes one HTTP request with `curl`, and verifies the status, content type, content length, and exact response body.

## How the request flows

```mermaid
sequenceDiagram
    participant C as curl / browser
    participant K as Linux kernel
    participant S as C server
    S->>K: socket(AF_INET, SOCK_STREAM, 0)
    S->>K: bind(127.0.0.1:8080)
    S->>K: listen()
    C->>K: connect()
    S->>K: accept()
    C->>S: HTTP request bytes
    S->>K: recv() until CRLF CRLF
    S->>K: send() response bytes
    S->>K: close()
    K-->>C: HTTP/1.1 200 OK + hello\n
```

## Repository layout

```text
src/server.c              C implementation
tests/smoke.sh             Local end-to-end test
docs/en/guide.md           English explanation
docs/ru/guide.md           Russian explanation
docs/uz/guide.md           Uzbek explanation
site/index.html            Small multilingual GitHub Pages landing page
.github/workflows/ci.yml  Build and smoke test on GitHub Actions
.github/workflows/pages.yml  Optional GitHub Pages deployment
 Makefile                  Build, run, test, clean
```

## Important limitations

This teaching server:

- binds only to IPv4 loopback (`127.0.0.1`), so other devices cannot connect;
- accepts one client and then closes the listening socket;
- reads at most 4096 header bytes, one byte per `recv()` call for clarity;
- detects the end of headers but does not parse or validate the request line or fields;
- does not read or process a request body;
- has no timeout, routing, concurrency, keep-alive, or TLS/HTTPS support.

TCP is a byte stream, not a message protocol. A real server must handle partial reads, multiple requests, request bodies, timeouts, malformed input, and resource limits carefully. This project demonstrates only the first concepts.

## Publish the repository and deploy its documentation

See [PUBLISHING.md](PUBLISHING.md) for suggested GitHub repository settings, exact `git` commands, and the Pages setup in English, Uzbek, and Russian.

### GitHub Pages details

The repository includes a workflow at `.github/workflows/pages.yml` that publishes the static page in `site/`.

1. Create a GitHub repository named `c-http-server-lab` and push this project to the `main` branch.
2. Open **Settings → Pages** in the repository.
3. Under **Build and deployment**, choose **GitHub Actions** as the source.
4. The Pages workflow will run on a push that changes `site/`, or you can start it manually from **Actions**.
5. After the workflow succeeds, GitHub shows the published URL in the workflow run and the Pages settings.

The C server itself is a local command-line learning program; GitHub Pages hosts the documentation page, not the C process.

## Source and further reading

This repository is an original educational explanation and implementation inspired by the concepts demonstrated in Trish's Devlogz tutorial, [Build an HTTP Server in C on Linux With curl](https://devlogz.com/topics/networking/http-server-c/). The tutorial identifies its sample as a teaching adaptation of Brian Hall's public-domain stream-server example. This repository does not republish the article; see the guides for the concepts and source links.

For the protocol details, see [RFC 9112 — HTTP/1.1](https://www.rfc-editor.org/rfc/rfc9112). For socket API details, see the Linux man-pages for [`socket(2)`](https://man7.org/linux/man-pages/man2/socket.2.html), [`bind(2)`](https://man7.org/linux/man-pages/man2/bind.2.html), [`listen(2)`](https://man7.org/linux/man-pages/man2/listen.2.html), [`accept(2)`](https://man7.org/linux/man-pages/man2/accept.2.html), [`recv(2)`](https://man7.org/linux/man-pages/man2/recv.2.html), and [`send(2)`](https://man7.org/linux/man-pages/man2/send.2.html).

## License

The code and original documentation in this repository are released under the [MIT License](LICENSE). External sources remain the property of their respective authors and are linked for attribution and further study.
