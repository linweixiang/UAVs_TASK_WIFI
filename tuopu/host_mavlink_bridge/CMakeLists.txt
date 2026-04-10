cmake_minimum_required(VERSION 3.8)
project(host_mavlink_bridge)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

include_directories(
  include
  /usr/include
  /usr/local/include
)

add_executable(host_bridge
  src/mavlink.cpp
)

ament_target_dependencies(host_bridge
  rclcpp
)

target_include_directories(host_bridge PUBLIC
  include
)

install(TARGETS
  host_bridge
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
