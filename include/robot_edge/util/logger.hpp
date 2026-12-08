#pragma once

#include <string>

namespace robot_edge {

enum class LogLevel { kDebug, kInfo, kWarn, kError };

void SetLogLevel(LogLevel level);
LogLevel ParseLogLevel(const std::string& text);
void Log(LogLevel level, const std::string& message);

inline void LogDebug(const std::string& m) {
  Log(LogLevel::kDebug, m);
}
inline void LogInfo(const std::string& m) {
  Log(LogLevel::kInfo, m);
}
inline void LogWarn(const std::string& m) {
  Log(LogLevel::kWarn, m);
}
inline void LogError(const std::string& m) {
  Log(LogLevel::kError, m);
}

}  // namespace robot_edge
