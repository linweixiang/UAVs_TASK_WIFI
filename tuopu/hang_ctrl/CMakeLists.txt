cmake_minimum_required(VERSION 3.8)
project(hang_ctrl)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(ZeroMQ REQUIRED)

include_directories(/usr/include/mavlink) 
include_directories(${EIGEN3_INCLUDE_DIR})

# 1. 编译发送端 (test.cpp -> zmq_sender)
add_executable(zmq_sender src/test.cpp)
target_link_libraries(zmq_sender
  rclcpp::rclcpp
  zmq
) 
# 2. 编译接收端 (test_h.cpp -> zmq_receiver)
add_executable(zmq_receiver src/test_ljh.cpp)
target_link_libraries(zmq_receiver
  rclcpp::rclcpp
  zmq
) 
# 安装路径设置 (重要：为了让 launch 找到可执行文件)
install(TARGETS
  zmq_sender
  zmq_receiver
  DESTINATION lib/${PROJECT_NAME}
) 
# 安装 launch 文件夹
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)
 
# if(BUILD_TESTING)
#   find_package(ament_lint_auto REQUIRED)
#   # the following line skips the linter which checks for copyrights
#   # comment the line when a copyright and license is added to all source files
#   set(ament_cmake_copyright_FOUND TRUE)
#   # the following line skips cpplint (only works in a git repo)
#   # comment the line when this package is in a git repo and when
#   # a copyright and license is added to all source files
#   set(ament_cmake_cpplint_FOUND TRUE)
#   ament_lint_auto_find_test_dependencies()
# endif()

ament_package()

 