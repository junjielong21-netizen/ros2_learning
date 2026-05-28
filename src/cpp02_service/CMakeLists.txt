cmake_minimum_required(VERSION 3.8)
project(cpp02_service)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(base_interfaces_demo REQUIRED)

add_executable(cpp02_service src/cpp02_service.cpp)
add_executable(cpp02_client src/cpp02_client.cpp)
target_include_directories(cpp02_service PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_features(cpp02_service PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17
target_compile_features(cpp02_client PUBLIC cxx_std_17)
ament_target_dependencies(
  "cpp02_service"
  "rclcpp"
  "base_interfaces_demo"
)
ament_target_dependencies(
  "cpp02_client"
  "rclcpp"
  "base_interfaces_demo"
)

install(TARGETS 
  cpp02_service
  cpp02_client
  DESTINATION lib/${PROJECT_NAME})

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
