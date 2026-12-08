#include "robot_edge/util/config.hpp"

#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace robot_edge {
namespace {

std::string Trim(const std::string& in) {
  size_t b = 0;
  while (b < in.size() && std::isspace(static_cast<unsigned char>(in[b]))) {
    ++b;
  }
  size_t e = in.size();
  while (e > b && std::isspace(static_cast<unsigned char>(in[e - 1]))) {
    --e;
  }
  return in.substr(b, e - b);
}

double RequireDouble(const std::unordered_map<std::string, std::string>& m,
                     const std::string& key, double fallback) {
  auto it = m.find(key);
  if (it == m.end()) {
    return fallback;
  }
  return std::stod(it->second);
}

int RequireInt(const std::unordered_map<std::string, std::string>& m,
               const std::string& key, int fallback) {
  auto it = m.find(key);
  if (it == m.end()) {
    return fallback;
  }
  return std::stoi(it->second);
}

}  // namespace

std::unordered_map<std::string, std::string> ParseSimpleYaml(const std::string& text) {
  std::unordered_map<std::string, std::string> out;
  std::istringstream ss(text);
  std::string line;
  while (std::getline(ss, line)) {
    auto hash = line.find('#');
    if (hash != std::string::npos) {
      line = line.substr(0, hash);
    }
    line = Trim(line);
    if (line.empty()) {
      continue;
    }
    auto colon = line.find(':');
    if (colon == std::string::npos) {
      throw std::runtime_error("invalid config line: " + line);
    }
    auto key = Trim(line.substr(0, colon));
    auto value = Trim(line.substr(colon + 1));
    if (!value.empty() && value.front() == '"' && value.back() == '"') {
      value = value.substr(1, value.size() - 2);
    }
    out[key] = value;
  }
  return out;
}

AgentConfig LoadConfig(const std::string& path) {
  std::ifstream in(path);
  if (!in) {
    throw std::runtime_error("failed to open config: " + path);
  }
  std::ostringstream oss;
  oss << in.rdbuf();
  const auto kv = ParseSimpleYaml(oss.str());

  AgentConfig cfg;
  cfg.control_hz = RequireDouble(kv, "control_hz", cfg.control_hz);
  cfg.imu_noise = RequireDouble(kv, "imu_noise", cfg.imu_noise);
  cfg.odom_noise = RequireDouble(kv, "odom_noise", cfg.odom_noise);
  cfg.filter_alpha = RequireDouble(kv, "filter_alpha", cfg.filter_alpha);
  cfg.max_linear_vel = RequireDouble(kv, "max_linear_vel", cfg.max_linear_vel);
  cfg.max_angular_vel = RequireDouble(kv, "max_angular_vel", cfg.max_angular_vel);
  cfg.health_port = RequireInt(kv, "health_port", cfg.health_port);
  if (auto it = kv.find("log_level"); it != kv.end()) {
    cfg.log_level = it->second;
  }
  return cfg;
}

}  // namespace robot_edge
