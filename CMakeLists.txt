cmake_minimum_required(VERSION 3.16)
project(robot_edge_agent VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ROBOT_EDGE_BUILD_TESTS "Build unit tests" ON)

add_library(robot_edge_lib
  src/util/config.cpp
  src/util/logger.cpp
  src/core/clock.cpp
  src/core/state_machine.cpp
  src/sensing/imu_simulator.cpp
  src/sensing/odometry_simulator.cpp
  src/sensing/simple_filter.cpp
  src/control/controller.cpp
  src/net/health_server.cpp
)
target_include_directories(robot_edge_lib PUBLIC include)
target_compile_options(robot_edge_lib PRIVATE -Wall -Wextra -Wpedantic)

if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm" OR CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64")
  target_compile_definitions(robot_edge_lib PUBLIC ROBOT_EDGE_ON_TARGET=1)
endif()

add_executable(robot_edge_agent src/main.cpp)
target_link_libraries(robot_edge_agent PRIVATE robot_edge_lib pthread)

include(GNUInstallDirs)
install(TARGETS robot_edge_agent RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES configs/agent.yaml DESTINATION ${CMAKE_INSTALL_SYSCONFDIR}/robot-edge)
install(PROGRAMS packaging/run.sh packaging/stop.sh DESTINATION ${CMAKE_INSTALL_BINDIR})

if(ROBOT_EDGE_BUILD_TESTS)
  enable_testing()
  include(FetchContent)
  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)

  add_executable(robot_edge_tests
    tests/test_filter.cpp
    tests/test_state_machine.cpp
    tests/test_controller.cpp
    tests/test_config.cpp
  )
  target_link_libraries(robot_edge_tests PRIVATE robot_edge_lib GTest::gtest_main)
  include(GoogleTest)
  gtest_discover_tests(robot_edge_tests)
endif()
