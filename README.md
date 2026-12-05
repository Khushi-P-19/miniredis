# MiniRedis

An in-memory Redis-compatible server in C++, built from scratch to learn
Linux sockets, epoll, protocol parsing, data structures and persistence.

## Build and test (Linux / WSL2)

```
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
./build/miniredis 6380          # then in another shell:  printf 'PING\r\n' | nc 127.0.0.1 6380
```

Sanitizer build (catches memory bugs): add `-DMINIREDIS_SANITIZE=ON` to the first command.

## Roadmap

- **v1**: epoll single-threaded TCP server, RESP parser, GET/SET/DEL
- **v2**: TTL (min-heap), LRU eviction, sorted sets on a skip list (ZADD/ZRANGE)
- **v3**: append-only file with crash recovery, benchmark table (measured)
