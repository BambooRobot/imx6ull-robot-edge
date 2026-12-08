#include "robot_edge/sensing/odometry_simulator.hpp"

#include <cmath>

namespace robot_edge {

OdometrySimulator::OdometrySimulator(double noise_std)
    : noise_std_(noise_std), seed_(13) {}

double OdometrySimulator::NextNoise() {
  seed_ = seed_ * 1664525u + 1013904223u;
  const double u = static_cast<double>(seed_ & 0xFFFFFFu) / static_cast<double>(0xFFFFFFu);
  return (u * 2.0 - 1.0) * noise_std_;
}

OdometrySample OdometrySimulator::Step(double dt, double cmd_vx, double cmd_vyaw) {
  pose_.yaw += cmd_vyaw * dt;
  pose_.x += cmd_vx * std::cos(pose_.yaw) * dt;
  pose_.y += cmd_vx * std::sin(pose_.yaw) * dt;

  OdometrySample s;
  s.x = pose_.x + NextNoise() * 0.01;
  s.y = pose_.y + NextNoise() * 0.01;
  s.yaw = pose_.yaw + NextNoise() * 0.01;
  s.vx = cmd_vx + NextNoise();
  s.vyaw = cmd_vyaw + NextNoise();
  s.t += dt;
  return s;
}

}  // namespace robot_edge
