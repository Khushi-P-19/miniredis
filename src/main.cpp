// main.cpp - entry point. Kept tiny on purpose: all logic is in the library
// so tests can exercise it without starting a separate process.
#include <cstdio>
#include <cstdlib>
#include <exception>

#include "server.h"

int main(int argc, char** argv) {
  int port = 6380;  // real Redis uses 6379; we sit next to it
  if (argc > 1) port = std::atoi(argv[1]);

  try {
    miniredis::Server server(static_cast<std::uint16_t>(port));
    server.listen();
    std::printf("MiniRedis listening on 127.0.0.1:%u\n", server.port());
    std::fflush(stdout);
    server.run();
  } catch (const std::exception& e) {
    std::fprintf(stderr, "fatal: %s\n", e.what());
    return 1;
  }
  return 0;
}
