// server.h - the TCP server's public interface.
//
// v1 step 1: a *blocking* server. It handles one client at a time:
// accept() a connection, read lines from it, answer PING with +PONG,
// and only when that client disconnects does it accept the next one.
// That limitation is on purpose: step 2 replaces it with epoll.
#pragma once

#include <atomic>
#include <cstdint>
#include <string>

namespace miniredis {

class Server {
 public:
  // port 0 means "let the kernel pick a free port" (handy for tests).
  explicit Server(std::uint16_t port);
  ~Server();

  Server(const Server&) = delete;             // owns a file descriptor,
  Server& operator=(const Server&) = delete;  // so copying makes no sense

  // Create the listening socket: socket() -> bind() -> listen().
  // Throws std::system_error on failure.
  void listen();

  // The port actually bound (useful when constructed with port 0).
  std::uint16_t port() const { return port_; }

  // Accept and serve clients until stop() is called.
  void run();

  // Ask run() to return. Safe to call from another thread.
  void stop();

 private:
  void serve_client(int client_fd);

  std::uint16_t port_;
  [[maybe_unused]]int listen_fd_ = -1;
  std::atomic<bool> stopping_{false};
};

// Turn one request line into one reply. Pure function, easy to unit test.
std::string handle_line(const std::string& line);

}  // namespace miniredis
