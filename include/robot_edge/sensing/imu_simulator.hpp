#pragma once

#include "robot_edge/sensing/types.hpp"

namespace robot_edge {

class ImuSimulator {
 public:
  explicit ImuSimulator(double noise_std = 0.02);
  ImuSample Sample(double t, double commanded_vyaw);

 private:
  double noise_std_;
  unsigned seed_;
  double NextNoise();
};

}  // namespace robot_edge
