#include <atomic>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>

#include "robot_edge/control/controller.hpp"
#include "robot_edge/core/clock.hpp"
#include "robot_edge/core/state_machine.hpp"
#include "robot_edge/net/health_server.hpp"
#include "robot_edge/sensing/imu_simulator.hpp"
#include "robot_edge/sensing/odometry_simulator.hpp"
#include "robot_edge/sensing/simple_filter.hpp"
#include "robot_edge/util/config.hpp"
#include "robot_edge/util/logger.hpp"

namespace {

std::atomic<bool> g_run{true};

void OnSignal(int) {
  g_run = false;
}

std::string GetArg(int argc, char** argv, const char* key, const char* fallback) {
  for (int i = 1; i + 1 < argc; ++i) {
    if (std::strcmp(argv[i], key) == 0) {
      return argv[i + 1];
    }
  }
  return fallback;
}

}  // namespace

int main(int argc, char** argv) {
  std::signal(SIGINT, OnSignal);
  std::signal(SIGTERM, OnSignal);

  const std::string config_path = GetArg(argc, argv, "--config", "configs/agent.yaml");
  robot_edge::AgentConfig cfg;
  try {
    cfg = robot_edge::LoadConfig(config_path);
  } catch (const std::exception& ex) {
    robot_edge::LogError(std::string("config error: ") + ex.what());
    return 1;
  }

  robot_edge::SetLogLevel(robot_edge::ParseLogLevel(cfg.log_level));
  robot_edge::LogInfo("robot_edge_agent starting, config=" + config_path);

  robot_edge::StateMachine sm;
  sm.Start();

  robot_edge::ImuSimulator imu(cfg.imu_noise);
  robot_edge::OdometrySimulator odom(cfg.odom_noise);
  robot_edge::SimpleFilter filter(cfg.filter_alpha);
  robot_edge::Controller controller({cfg.max_linear_vel, cfg.max_angular_vel});
  robot_edge::HealthServer health(cfg.health_port);
  health.Start();

  const robot_edge::Pose2D goal{1.0, 0.5, 0.0};
  const double dt = 1.0 / cfg.control_hz;
  auto next = robot_edge::SteadyClock::Now();
  std::uint64_t tick = 0;
  double t = 0.0;
  robot_edge::Twist cmd;

  while (g_run && sm.state() == robot_edge::AgentState::kRunning) {
    next += std::chrono::duration_cast<std::chrono::steady_clock::duration>(
        std::chrono::duration<double>(dt));

    const auto imu_s = imu.Sample(t, cmd.vyaw);
    const auto odom_s = odom.Step(dt, cmd.vx, cmd.vyaw);
    const auto pose = filter.Update(odom_s, imu_s);
    cmd = controller.Compute(pose, goal);

    robot_edge::HealthSnapshot snap;
    snap.state = sm.state_name();
    snap.pose_x = pose.x;
    snap.pose_y = pose.y;
    snap.pose_yaw = pose.yaw;
    snap.cmd_vx = cmd.vx;
    snap.cmd_vyaw = cmd.vyaw;
    snap.tick = tick;
    snap.ok = true;
    health.Update(snap);

    if (tick % static_cast<std::uint64_t>(cfg.control_hz) == 0) {
      std::ostringstream oss;
      oss << "tick=" << tick << " pose=(" << pose.x << "," << pose.y << "," << pose.yaw << ") cmd=("
          << cmd.vx << "," << cmd.vyaw << ")";
      robot_edge::LogInfo(oss.str());
    }

    ++tick;
    t += dt;
    robot_edge::SteadyClock::SleepUntil(next);
  }

  sm.Shutdown();
  health.Stop();
  robot_edge::LogInfo("robot_edge_agent stopped");
  return 0;
}
