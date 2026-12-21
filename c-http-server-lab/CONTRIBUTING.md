# Contributing

Thanks for helping improve this learning project.

## Before opening a pull request

1. Keep the project beginner-friendly and Linux/POSIX-focused.
2. Explain non-obvious socket and HTTP behavior in comments or documentation.
3. Run `make clean all test` and include the result in your pull request.
4. Update the English, Russian, and Uzbek guides when changing learner-facing behavior.
5. Do not describe this one-client teaching server as production-ready.

## Suggested changes

Good contributions include clearer explanations, portability notes, tests, diagrams, and small learning exercises. Larger features (multiple clients, request parsing, timeouts, TLS) should be added as separate stages so the core example remains understandable.

## Code style

Use C11, enable compiler warnings, check system-call return values, and handle partial reads/writes explicitly. Keep functions small and name variables according to their role.
