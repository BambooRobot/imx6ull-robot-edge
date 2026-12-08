#include "robot_edge/control/controller.hpp"

#include <algorithm>
#include <cmath>

namespace robot_edge {

Controller::Controller(ControllerLimits limits) : limits_(limits) {}

Twist Controller::Compute(const Pose2D& pose, const Pose2D& goal) const {
  const double dx = goal.x - pose.x;
  const double dy = goal.y - pose.y;
  const double dist = std::hypot(dx, dy);
  const double desired_yaw = std::atan2(dy, dx);

  double yaw_err = desired_yaw - pose.yaw;
  while (yaw_err > M_PI) yaw_err -= 2.0 * M_PI;
  while (yaw_err < -M_PI) yaw_err += 2.0 * M_PI;

  Twist cmd;
  if (dist < 0.05) {
    return cmd;
  }

  cmd.vyaw = std::clamp(1.5 * yaw_err, -limits_.max_angular_vel, limits_.max_angular_vel);
  const double heading_ok = std::max(0.0, 1.0 - std::abs(yaw_err));
  cmd.vx = std::clamp(0.5 * dist * heading_ok, 0.0, limits_.max_linear_vel);
  return cmd;
}

}  // namespace robot_edge
