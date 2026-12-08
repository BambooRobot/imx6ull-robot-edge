#include "robot_edge/sensing/simple_filter.hpp"

#include <cmath>

namespace robot_edge {

SimpleFilter::SimpleFilter(double alpha) : alpha_(alpha) {}

Pose2D SimpleFilter::Update(const OdometrySample& odom, const ImuSample& imu) {
  (void)imu;
  if (!initialized_) {
    estimate_.x = odom.x;
    estimate_.y = odom.y;
    estimate_.yaw = odom.yaw;
    initialized_ = true;
    return estimate_;
  }

  estimate_.x = (1.0 - alpha_) * estimate_.x + alpha_ * odom.x;
  estimate_.y = (1.0 - alpha_) * estimate_.y + alpha_ * odom.y;

  double dyaw = odom.yaw - estimate_.yaw;
  while (dyaw > M_PI) dyaw -= 2.0 * M_PI;
  while (dyaw < -M_PI) dyaw += 2.0 * M_PI;
  estimate_.yaw += alpha_ * dyaw;
  return estimate_;
}

}  // namespace robot_edge
