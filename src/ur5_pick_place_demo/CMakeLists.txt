cmake_minimum_required(VERSION 3.8)
project(ur5_pick_place_demo)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(trajectory_msgs REQUIRED)
find_package(control_msgs REQUIRED)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

add_executable(state_monitor src/state_monitor.cpp)

ament_target_dependencies(
  state_monitor
  rclcpp
  sensor_msgs
)

add_executable(task_node src/task_node.cpp)

ament_target_dependencies(
  task_node
  rclcpp
  trajectory_msgs
)

add_executable (arm_executor src/arm_executor)

ament_target_dependencies(
  arm_executor
  rclcpp
  rclcpp_action
  trajectory_msgs
  control_msgs
)

install(
  TARGETS 
  state_monitor
  task_node
  arm_executor
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
