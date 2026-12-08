#pragma once

#include "robot_edge/sensing/types.hpp"

namespace robot_edge {

class SimpleFilter {
 public:
  explicit SimpleFilter(double alpha = 0.2);
  Pose2D Update(const OdometrySample& odom, const ImuSample& imu);

 private:
  double alpha_;
  Pose2D estimate_{};
  bool initialized_{false};
};

}  // namespace robot_edge
