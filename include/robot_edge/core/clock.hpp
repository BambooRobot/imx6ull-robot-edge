#pragma once

#include <chrono>
#include <cstdint>

namespace robot_edge {

class SteadyClock {
 public:
  using TimePoint = std::chrono::steady_clock::time_point;

  static TimePoint Now();
  static double SecondsSince(TimePoint start);
  static void SleepUntil(TimePoint deadline);
  static std::int64_t UnixMillis();
};

}  // namespace robot_edge
