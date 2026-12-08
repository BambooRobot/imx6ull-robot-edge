#include "robot_edge/sensing/imu_simulator.hpp"

#include <cmath>

namespace robot_edge {

ImuSimulator::ImuSimulator(double noise_std) : noise_std_(noise_std), seed_(7) {}

double ImuSimulator::NextNoise() {
  seed_ = seed_ * 1664525u + 1013904223u;
  const double u = static_cast<double>(seed_ & 0xFFFFFFu) / static_cast<double>(0xFFFFFFu);
  return (u * 2.0 - 1.0) * noise_std_;
}

ImuSample ImuSimulator::Sample(double t, double commanded_vyaw) {
  ImuSample s;
  s.t = t;
  s.ax = NextNoise();
  s.ay = NextNoise();
  s.az = 9.81 + NextNoise();
  s.gz = commanded_vyaw + NextNoise();
  return s;
}

}  // namespace robot_edge
