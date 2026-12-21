#!/usr/bin/env bash
set -euo pipefail

SERVER_BIN="${1:-./build/http-server}"
PORT="${TEST_PORT:-18081}"
TMP_DIR="$(mktemp -d)"
SERVER_PID=""

cleanup() {
    if [[ -n "$SERVER_PID" ]] && kill -0 "$SERVER_PID" 2>/dev/null; then
        kill "$SERVER_PID" 2>/dev/null || true
        wait "$SERVER_PID" 2>/dev/null || true
    fi
    rm -rf "$TMP_DIR"
}
trap cleanup EXIT

"$SERVER_BIN" "$PORT" >"$TMP_DIR/server.log" 2>&1 &
SERVER_PID=$!

# The server prints this after bind/listen and before blocking in accept().
for _ in $(seq 1 50); do
    if grep -q "Waiting on 127.0.0.1:$PORT" "$TMP_DIR/server.log"; then
        break
    fi
    if ! kill -0 "$SERVER_PID" 2>/dev/null; then
        cat "$TMP_DIR/server.log" >&2
        echo "Server exited before becoming ready." >&2
        exit 1
    fi
    sleep 0.1
done

grep -q "Waiting on 127.0.0.1:$PORT" "$TMP_DIR/server.log" || {
    cat "$TMP_DIR/server.log" >&2
    echo "Server did not become ready." >&2
    exit 1
}

curl --noproxy '*' --http1.1 -sS \
    -D "$TMP_DIR/headers.txt" \
    -o "$TMP_DIR/body.txt" \
    "http://127.0.0.1:$PORT/"

tr -d '\r' < "$TMP_DIR/headers.txt" > "$TMP_DIR/headers-normalized.txt"
printf 'hello\n' > "$TMP_DIR/expected-body.txt"

grep -q '^HTTP/1.1 200 OK$' "$TMP_DIR/headers-normalized.txt"
grep -qi '^Content-Type: text/plain; charset=utf-8$' "$TMP_DIR/headers-normalized.txt"
grep -qi '^Content-Length: 6$' "$TMP_DIR/headers-normalized.txt"
cmp "$TMP_DIR/expected-body.txt" "$TMP_DIR/body.txt"

wait "$SERVER_PID"
SERVER_PID=""

echo "PASS: server returned HTTP 200 and the expected 6-byte body."
