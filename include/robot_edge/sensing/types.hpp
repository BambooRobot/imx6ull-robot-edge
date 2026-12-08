#pragma once

namespace robot_edge {

struct ImuSample {
  double ax{0};
  double ay{0};
  double az{0};
  double gz{0};
  double t{0};
};

struct OdometrySample {
  double x{0};
  double y{0};
  double yaw{0};
  double vx{0};
  double vyaw{0};
  double t{0};
};

struct Pose2D {
  double x{0};
  double y{0};
  double yaw{0};
};

}  // namespace robot_edge
