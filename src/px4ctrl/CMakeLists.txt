# cmake_minimum_r# equired(VERSION 3.8)
# project(px4ctrl)

# if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
#   add_compile_options(-Wall -Wextra -Wpedantic)
# endif()

# # find dependencies
# find_package(ament_cmake REQUIRED)
# # uncomment the following section in order to fill in
# # further dependencies manually.
# # find_package(<dependency> REQUIRED)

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

# ament_package()


cmake_minimum_required(VERSION 3.8)
project(px4ctrl)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找依赖包
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(mavros_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(quadrotor_msgs REQUIRED)   # 自定义消息包
find_package(uav_utils REQUIRED)        # 工具库，若不存在可移除或替换
find_package(Eigen3 REQUIRED)
find_package(px4_msgs REQUIRED)
# 如果有其他依赖，在这里添加

# 包含目录
include_directories(include)   # 假设头文件在 include 目录下

# 列出所有源文件
set(SOURCES
  src/px4ctrl_node.cpp
  src/PX4CtrlParam.cpp
  src/PX4CtrlFSM.cpp
  src/controller.cpp
  src/input.cpp
)

# 添加可执行文件
add_executable(px4ctrl_node ${SOURCES})

# 链接依赖
ament_target_dependencies(px4ctrl_node
  rclcpp
  mavros_msgs
  nav_msgs
  geometry_msgs
  sensor_msgs
  quadrotor_msgs
  uav_utils
  px4_msgs
)

# 链接 Eigen（非 ament 包，使用 target_link_libraries）
target_link_libraries(px4ctrl_node Eigen3::Eigen)

# 安装可执行文件到 lib 目录
install(TARGETS px4ctrl_node
  DESTINATION lib/${PROJECT_NAME}
)
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
  OPTIONAL  # 如果目录不存在也不报错
)

# 安装配置文件（如果存在）
install(DIRECTORY config
  DESTINATION share/${PROJECT_NAME}
  OPTIONAL
)
# 如果有 launch 文件或配置文件，可以安装
# install(DIRECTORY launch
#   DESTINATION share/${PROJECT_NAME}
# )

# 测试相关
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # 跳过版权检查（根据需要调整）
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

# 打包
ament_package()
