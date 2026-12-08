#include "robot_edge/control/controller.hpp"

#include <gtest/gtest.h>

TEST(ControllerTest, MovesTowardGoal) {
  robot_edge::Controller c;
  robot_edge::Pose2D pose{0, 0, 0};
  robot_edge::Pose2D goal{1, 0, 0};
  const auto cmd = c.Compute(pose, goal);
  EXPECT_GT(cmd.vx, 0.0);
}
