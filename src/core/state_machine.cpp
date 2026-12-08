#include "robot_edge/core/state_machine.hpp"

namespace robot_edge {

const char* StateMachine::state_name() const {
  switch (state_) {
    case AgentState::kInit:
      return "init";
    case AgentState::kIdle:
      return "idle";
    case AgentState::kRunning:
      return "running";
    case AgentState::kFault:
      return "fault";
    case AgentState::kShutdown:
      return "shutdown";
  }
  return "unknown";
}

bool StateMachine::Start() {
  if (state_ == AgentState::kInit || state_ == AgentState::kIdle) {
    state_ = AgentState::kRunning;
    return true;
  }
  return false;
}

bool StateMachine::Stop() {
  if (state_ == AgentState::kRunning) {
    state_ = AgentState::kIdle;
    return true;
  }
  return false;
}

bool StateMachine::Fault(const std::string& reason) {
  if (state_ == AgentState::kShutdown) {
    return false;
  }
  state_ = AgentState::kFault;
  last_fault_ = reason;
  return true;
}

bool StateMachine::ClearFault() {
  if (state_ != AgentState::kFault) {
    return false;
  }
  state_ = AgentState::kIdle;
  last_fault_.clear();
  return true;
}

bool StateMachine::Shutdown() {
  state_ = AgentState::kShutdown;
  return true;
}

}  // namespace robot_edge
