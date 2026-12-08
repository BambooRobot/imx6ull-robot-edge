#pragma once

#include <string>

namespace robot_edge {

enum class AgentState { kInit, kIdle, kRunning, kFault, kShutdown };

class StateMachine {
 public:
  AgentState state() const { return state_; }
  const char* state_name() const;

  bool Start();
  bool Stop();
  bool Fault(const std::string& reason);
  bool ClearFault();
  bool Shutdown();

  const std::string& last_fault() const { return last_fault_; }

 private:
  AgentState state_{AgentState::kInit};
  std::string last_fault_;
};

}  // namespace robot_edge
