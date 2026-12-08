#include <gtest/gtest.h>

#include "robot_edge/sensing/simple_filter.hpp"

TEST(FilterTest, InitializesFromFirstSample) {
  robot_edge::SimpleFilter filter(0.5);
  robot_edge::OdometrySample odom;
  odom.x = 1.0;
  odom.y = 2.0;
  odom.yaw = 0.3;
  robot_edge::ImuSample imu;
  const auto pose = filter.Update(odom, imu);
  EXPECT_DOUBLE_EQ(pose.x, 1.0);
  EXPECT_DOUBLE_EQ(pose.y, 2.0);
  EXPECT_DOUBLE_EQ(pose.yaw, 0.3);
}
