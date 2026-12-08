#pragma once

#include "robot_edge/sensing/types.hpp"

namespace robot_edge {

class OdometrySimulator {
 public:
  explicit OdometrySimulator(double noise_std = 0.01);
  OdometrySample Step(double dt, double cmd_vx, double cmd_vyaw);

 private:
  double noise_std_;
  unsigned seed_;
  Pose2D pose_{};
  double NextNoise();
};

}  // namespace robot_edge
