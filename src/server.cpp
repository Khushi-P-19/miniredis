// server.cpp - YOUR file. Lesson 2: you write this.
//
// Contract (see server.h and tests/test_server.cpp):
//   handle_line("PING") -> "+PONG\r\n", anything else -> "-ERR unknown command\r\n"
//   Server::listen()  socket -> setsockopt(SO_REUSEADDR) -> bind 127.0.0.1:port
//                     -> getsockname (port 0 = kernel picks) -> listen
//   Server::run()     accept clients one at a time until stop()
//   Server::stop()    set stopping_, shutdown(listen_fd_) to wake accept()
//   serve_client()    buffer recv() bytes, reply once per full '\n' line
//                     (strip a trailing '\r'), use send with MSG_NOSIGNAL
//
// Right now everything is a stub, so it compiles but the tests FAIL (red).
// Your job: make all 6 tests pass (green) without changing the tests.
#include "server.h"

namespace miniredis {

std::string handle_line(const std::string& /*line*/) { return ""; }

Server::Server(std::uint16_t port) : port_(port) {}
Server::~Server() {}

void Server::listen() {}
void Server::run() {}
void Server::stop() {}
void Server::serve_client(int /*client_fd*/) {}

}  // namespace miniredis
