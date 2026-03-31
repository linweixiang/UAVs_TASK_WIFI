cmake_minimum_required(VERSION 3.8)
project(odom_bridge)

# 1. 编译选项
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -std=c++17)
endif()

# 2. 查找依赖
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(nav_msgs REQUIRED)

# 3. 添加可执行文件 (必须在 ament_package 之前)
add_executable(odom_aggregator src/hightuopu.cpp)

# 4. 链接依赖
ament_target_dependencies(odom_aggregator rclcpp nav_msgs)

# 5. 设置安装路径 (必须在 ament_package 之前)
install(TARGETS
  odom_aggregator
  DESTINATION lib/${PROJECT_NAME}
)

# 6. 测试相关 (可选，保持原样即可)
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

 
ament_package()
