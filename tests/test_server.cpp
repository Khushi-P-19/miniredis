// test_server.cpp - tests that talk to a real server over a real TCP socket.
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <gtest/gtest.h>

#include <string>
#include <thread>

#include "server.h"

using miniredis::Server;

// --- Pure-function tests: no network involved -------------------------
TEST(HandleLine, PingReturnsPong) {
  EXPECT_EQ(miniredis::handle_line("PING"), "+PONG\r\n");
}

TEST(HandleLine, UnknownCommandReturnsError) {
  EXPECT_EQ(miniredis::handle_line("NOPE"), "-ERR unknown command\r\n");
}

// --- Socket tests ------------------------------------------------------
// A fixture: GoogleTest calls SetUp() before and TearDown() after each test.
// The server runs on a background thread *in the test only*; the server
// itself stays single-threaded.
class ServerTest : public ::testing::Test {
 protected:
  void SetUp() override {
    server_.listen();  // port 0 -> kernel picks a free one
    thread_ = std::thread([this] { server_.run(); });
  }
  void TearDown() override {
    server_.stop();
    thread_.join();
  }

  int connect_client() {
    int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(server_.port());
    EXPECT_EQ(::connect(fd, reinterpret_cast<sockaddr*>(&addr), sizeof addr), 0);
    return fd;
  }

  static void send_str(int fd, const std::string& s) {
    ASSERT_EQ(::send(fd, s.data(), s.size(), 0), static_cast<ssize_t>(s.size()));
  }

  // Read exactly n bytes (TCP may split them across several recv calls).
  static std::string recv_n(int fd, std::size_t n) {
    std::string out;
    char buf[256];
    while (out.size() < n) {
      ssize_t got = ::recv(fd, buf, std::min(sizeof buf, n - out.size()), 0);
      if (got <= 0) break;
      out.append(buf, static_cast<std::size_t>(got));
    }
    return out;
  }

  Server server_{0};
  std::thread thread_;
};

TEST_F(ServerTest, PingOverSocket) {
  int fd = connect_client();
  send_str(fd, "PING\r\n");
  EXPECT_EQ(recv_n(fd, 7), "+PONG\r\n");
  ::close(fd);
}

TEST_F(ServerTest, LineSplitAcrossTwoSends) {
  // Proves we buffer partial input instead of assuming 1 recv == 1 command.
  int fd = connect_client();
  send_str(fd, "PI");
  send_str(fd, "NG\r\n");
  EXPECT_EQ(recv_n(fd, 7), "+PONG\r\n");
  ::close(fd);
}

TEST_F(ServerTest, TwoCommandsInOneSend) {
  // The opposite case: one recv may carry several commands (pipelining).
  int fd = connect_client();
  send_str(fd, "PING\r\nFOO\r\n");
  EXPECT_EQ(recv_n(fd, 7 + 22), "+PONG\r\n-ERR unknown command\r\n");
  ::close(fd);
}

TEST_F(ServerTest, ClientsServedOneAfterAnother) {
  // Step 1 handles clients sequentially. Two in a row must both work.
  for (int i = 0; i < 2; ++i) {
    int fd = connect_client();
    send_str(fd, "PING\n");
    EXPECT_EQ(recv_n(fd, 7), "+PONG\r\n");
    ::close(fd);
  }
}
