#include "robot_edge/net/health_server.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <sstream>

namespace robot_edge {

HealthServer::HealthServer(int port) : port_(port) {}

HealthServer::~HealthServer() { Stop(); }

void HealthServer::Start() {
  if (running_.exchange(true)) {
    return;
  }
  thread_ = std::thread([this] { ThreadMain(); });
}

void HealthServer::Stop() {
  if (!running_.exchange(false)) {
    return;
  }
  // Unblock accept with a self-connect.
  int poke = ::socket(AF_INET, SOCK_STREAM, 0);
  if (poke >= 0) {
    sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<uint16_t>(port_));
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    ::connect(poke, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    ::close(poke);
  }
  if (thread_.joinable()) {
    thread_.join();
  }
}

void HealthServer::Update(const HealthSnapshot& snapshot) {
  std::lock_guard<std::mutex> lock(mu_);
  snapshot_ = snapshot;
}

std::string HealthServer::BuildBody() const {
  HealthSnapshot s;
  {
    std::lock_guard<std::mutex> lock(mu_);
    s = snapshot_;
  }
  std::ostringstream oss;
  oss << '{'
      << "\"ok\":" << (s.ok ? "true" : "false") << ','
      << "\"state\":\"" << s.state << "\","
      << "\"tick\":" << s.tick << ','
      << "\"pose\":{\"x\":" << s.pose_x << ",\"y\":" << s.pose_y << ",\"yaw\":" << s.pose_yaw
      << "},"
      << "\"cmd\":{\"vx\":" << s.cmd_vx << ",\"vyaw\":" << s.cmd_vyaw << '}'
      << '}';
  return oss.str();
}

void HealthServer::ThreadMain() {
  int server_fd = ::socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    return;
  }

  int yes = 1;
  setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

  sockaddr_in addr {};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(static_cast<uint16_t>(port_));
  if (bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
    ::close(server_fd);
    running_ = false;
    return;
  }
  if (listen(server_fd, 8) < 0) {
    ::close(server_fd);
    running_ = false;
    return;
  }

  while (running_) {
    const int client = ::accept(server_fd, nullptr, nullptr);
    if (client < 0) {
      continue;
    }
    if (!running_) {
      ::close(client);
      break;
    }

    char buf[1024];
    (void)::recv(client, buf, sizeof(buf), 0);
    const std::string body = BuildBody();
    std::ostringstream resp;
    resp << "HTTP/1.1 200 OK\r\n"
         << "Content-Type: application/json\r\n"
         << "Content-Length: " << body.size() << "\r\n"
         << "Connection: close\r\n\r\n"
         << body;
    const auto out = resp.str();
    (void)::send(client, out.data(), out.size(), 0);
    ::close(client);
  }

  ::close(server_fd);
}

}  // namespace robot_edge
