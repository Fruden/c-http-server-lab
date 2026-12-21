# Learning roadmap

The repository starts with a deliberately small, one-client server. Future steps should be separate lessons rather than silently turning the first example into a large framework.

1. **Parse the request line** — identify method, request target, and HTTP version.
2. **Handle request bodies** — support `Content-Length` correctly and define size limits.
3. **Read in chunks** — replace the one-byte teaching loop with buffered parsing.
4. **Add timeouts** — avoid waiting forever for an incomplete request.
5. **Serve multiple clients** — compare `fork`, threads, `select`, `poll`, and `epoll`.
6. **Add routing and static files** — return different responses for different paths.
7. **Understand persistent connections** — implement HTTP keep-alive and message framing carefully.
8. **Study TLS** — learn what HTTPS adds and why production deployments usually terminate TLS with a maintained server or reverse proxy.

Every step should include tests and an explicit security/limitations section. Do not expose the current teaching server to public traffic.
