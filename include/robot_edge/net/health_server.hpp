#pragma once

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <thread>

namespace robot_edge {

struct HealthSnapshot {
  std::string state{"init"};
  double pose_x{0};
  double pose_y{0};
  double pose_yaw{0};
  double cmd_vx{0};
  double cmd_vyaw{0};
  std::uint64_t tick{0};
  bool ok{true};
};

class HealthServer {
 public:
  explicit HealthServer(int port);
  ~HealthServer();

  HealthServer(const HealthServer&) = delete;
  HealthServer& operator=(const HealthServer&) = delete;

  void Start();
  void Stop();
  void Update(const HealthSnapshot& snapshot);

 private:
  void ThreadMain();
  std::string BuildBody() const;

  int port_;
  std::atomic<bool> running_{false};
  std::thread thread_;
  mutable std::mutex mu_;
  HealthSnapshot snapshot_;
};

}  // namespace robot_edge
