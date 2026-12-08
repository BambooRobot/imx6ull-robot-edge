#include "robot_edge/util/config.hpp"

#include <gtest/gtest.h>

TEST(ConfigTest, ParsesSimpleYaml) {
  const auto kv = robot_edge::ParseSimpleYaml("control_hz: 25\n# comment\nlog_level: debug\n");
  EXPECT_EQ(kv.at("control_hz"), "25");
  EXPECT_EQ(kv.at("log_level"), "debug");
}
