#include "robot_edge/core/clock.hpp"

#include <thread>

namespace robot_edge {

SteadyClock::TimePoint SteadyClock::Now() {
  return std::chrono::steady_clock::now();
}

double SteadyClock::SecondsSince(TimePoint start) {
  return std::chrono::duration<double>(Now() - start).count();
}

void SteadyClock::SleepUntil(TimePoint deadline) {
  std::this_thread::sleep_until(deadline);
}

std::int64_t SteadyClock::UnixMillis() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::system_clock::now().time_since_epoch())
      .count();
}

}  // namespace robot_edge
