cmake_minimum_required(VERSION 3.8)
project(bag2_reading_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rosbag2_transport REQUIRED)
find_package(sensor_msgs REQUIRED)

add_executable(simple_bag_reader src/simple_bag_reader.cpp) # src/*.cpp
ament_target_dependencies(simple_bag_reader sensor_msgs rosbag2_transport)
target_link_libraries(simple_bag_reader 
  rclcpp::rclcpp
  # sensor_msgs::sensor_msgs__rosidl_generator_cpp
  # sensor_msgs::sensor_msgs__rosidl_typesupport_cpp
  #sensor_msgs::sensor_msgs
  #${sensor_msgs_LIBRARIES}
) 

install(TARGETS
  simple_bag_reader 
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
