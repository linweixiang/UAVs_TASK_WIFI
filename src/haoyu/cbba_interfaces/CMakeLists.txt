cmake_minimum_required(VERSION 3.8)
project(cbba_interfaces)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

#找到自定义消息所需的功能包
find_package(rosidl_default_generators REQUIRED)
find_package(std_msgs REQUIRED)
#自定义消息
rosidl_generate_interfaces(${PROJECT_NAME}
  ${msg_files}
  "msg/CBBAResult.msg"
  "msg/CBBAState.msg"
  "msg/CBBAStateArray.msg"
  "msg/CBBATaskBid.msg"
  "msg/CBBATimeStamp.msg"
  "msg/CoverCheckbooking.msg"
  "msg/CPPState.msg"
  "msg/CPPStateArray.msg"
  "msg/State.msg"
  "msg/StateArray.msg"
  "msg/Task.msg"
  "msg/TaskArray.msg"
  DEPENDENCIES std_msgs
)

#依赖传播
ament_export_dependencies(rosidl_default_runtime std_msgs)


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

ament_package()
