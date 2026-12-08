#include "robot_edge/core/state_machine.hpp"

#include <gtest/gtest.h>

TEST(StateMachineTest, StartAndFault) {
  robot_edge::StateMachine sm;
  EXPECT_TRUE(sm.Start());
  EXPECT_STREQ(sm.state_name(), "running");
  EXPECT_TRUE(sm.Fault("watchdog"));
  EXPECT_STREQ(sm.state_name(), "fault");
  EXPECT_EQ(sm.last_fault(), "watchdog");
  EXPECT_TRUE(sm.ClearFault());
  EXPECT_STREQ(sm.state_name(), "idle");
}
