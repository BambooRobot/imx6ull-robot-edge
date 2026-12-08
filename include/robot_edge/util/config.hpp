#pragma once

#include <string>
#include <unordered_map>

namespace robot_edge {

struct AgentConfig {
  double control_hz{50.0};
  double imu_noise{0.02};
  double odom_noise{0.01};
  double filter_alpha{0.2};
  double max_linear_vel{0.4};
  double max_angular_vel{1.0};
  int health_port{8088};
  std::string log_level{"info"};
};

// Minimal YAML subset: "key: value" lines, '#' comments.
AgentConfig LoadConfig(const std::string& path);
std::unordered_map<std::string, std::string> ParseSimpleYaml(const std::string& text);

}  // namespace robot_edge
