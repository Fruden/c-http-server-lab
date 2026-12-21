# Security policy

This repository is an educational socket-programming exercise, not a hardened HTTP server.

- Bind address: `127.0.0.1` only.
- Capacity: one accepted client per process.
- Request handling: reads headers up to 4096 bytes but does not validate the HTTP method, target, version, or header fields.
- Request body: not parsed.
- Timeouts: not implemented.
- TLS/HTTPS: not implemented.

Do not expose this program to an untrusted network or use it to handle real users or sensitive data. For security issues in the teaching code or documentation, open a private security advisory in the GitHub repository when that feature is available, or report the issue to the repository maintainer.
