#define _POSIX_C_SOURCE 200809L

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define DEFAULT_PORT 8080
#define MAX_HEADER_BYTES 4096
#define LISTEN_BACKLOG 1

static const char RESPONSE_BODY[] = "hello\n";

static int parse_port(int argc, char *argv[], uint16_t *port_out)
{
    char *end = NULL;
    long value;

    if (argc > 2) {
        fprintf(stderr, "Usage: %s [port]\n", argv[0]);
        return -1;
    }

    if (argc == 1) {
        *port_out = DEFAULT_PORT;
        return 0;
    }

    errno = 0;
    value = strtol(argv[1], &end, 10);
    if (errno != 0 || argv[1][0] == '\0' || end == NULL || *end != '\0' ||
        value < 1 || value > 65535) {
        fprintf(stderr, "Invalid port: %s (expected 1..65535)\n", argv[1]);
        return -1;
    }

    *port_out = (uint16_t)value;
    return 0;
}

static int receive_headers(int client_fd)
{
    char buffer[MAX_HEADER_BYTES];
    size_t used = 0;

    /* Read one byte at a time to make the HTTP header terminator visible.
       This is intentionally simple, not an efficient production strategy. */
    while (used < sizeof buffer) {
        ssize_t received = recv(client_fd, buffer + used, 1, 0);

        if (received < 0 && errno == EINTR) {
            continue;
        }
        if (received < 0) {
            perror("recv");
            return -1;
        }
        if (received == 0) {
            fprintf(stderr, "Client closed before sending complete headers.\n");
            return -1;
        }

        used += (size_t)received;
        if (used >= 4 && memcmp(buffer + used - 4, "\r\n\r\n", 4) == 0) {
            return 0;
        }
    }

    fprintf(stderr, "Request headers exceeded %d bytes.\n", MAX_HEADER_BYTES);
    return -1;
}

static int send_all(int client_fd, const char *data, size_t length)
{
    size_t sent = 0;

    while (sent < length) {
        ssize_t amount = send(client_fd, data + sent, length - sent, MSG_NOSIGNAL);

        if (amount < 0 && errno == EINTR) {
            continue;
        }
        if (amount < 0) {
            perror("send");
            return -1;
        }
        if (amount == 0) {
            fprintf(stderr, "send returned 0 before the response was complete.\n");
            return -1;
        }

        sent += (size_t)amount;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    int listener_fd = -1;
    int client_fd = -1;
    int exit_code = EXIT_FAILURE;
    int reuse_address = 1;
    uint16_t port;
    struct sockaddr_in address = {0};
    char response[256];
    int response_length;

    /* Avoid process termination if a peer disconnects while we send. */
    signal(SIGPIPE, SIG_IGN);

    if (parse_port(argc, argv, &port) != 0) {
        return EXIT_FAILURE;
    }

    listener_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listener_fd < 0) {
        perror("socket");
        goto cleanup;
    }

    if (setsockopt(listener_fd, SOL_SOCKET, SO_REUSEADDR,
                   &reuse_address, sizeof reuse_address) < 0) {
        perror("setsockopt");
        goto cleanup;
    }

    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(listener_fd, (struct sockaddr *)&address, sizeof address) < 0) {
        perror("bind");
        goto cleanup;
    }

    if (listen(listener_fd, LISTEN_BACKLOG) < 0) {
        perror("listen");
        goto cleanup;
    }

    fprintf(stderr, "Waiting on 127.0.0.1:%u (one client only)\n", port);

    do {
        client_fd = accept(listener_fd, NULL, NULL);
    } while (client_fd < 0 && errno == EINTR);

    if (client_fd < 0) {
        perror("accept");
        goto cleanup;
    }

    close(listener_fd);
    listener_fd = -1;
    fprintf(stderr, "Client connected. Reading HTTP headers...\n");

    if (receive_headers(client_fd) != 0) {
        goto cleanup;
    }

    response_length = snprintf(
        response,
        sizeof response,
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain; charset=utf-8\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s",
        sizeof RESPONSE_BODY - 1,
        RESPONSE_BODY
    );

    if (response_length < 0 || (size_t)response_length >= sizeof response) {
        fprintf(stderr, "Could not build the HTTP response.\n");
        goto cleanup;
    }

    if (send_all(client_fd, response, (size_t)response_length) != 0) {
        goto cleanup;
    }

    fprintf(stderr, "Response sent. Closing connection.\n");
    exit_code = EXIT_SUCCESS;

cleanup:
    if (client_fd >= 0) {
        close(client_fd);
    }
    if (listener_fd >= 0) {
        close(listener_fd);
    }
    return exit_code;
}
