#pragma once

#include "robot_edge/sensing/types.hpp"

namespace robot_edge {

struct Twist {
  double vx{0};
  double vyaw{0};
};

struct ControllerLimits {
  double max_linear_vel{0.4};
  double max_angular_vel{1.0};
};

class Controller {
 public:
  explicit Controller(ControllerLimits limits = {});
  Twist Compute(const Pose2D& pose, const Pose2D& goal) const;

 private:
  ControllerLimits limits_;
};

}  // namespace robot_edge
