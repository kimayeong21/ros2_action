cmake_minimum_required(VERSION 3.8)
project(my_sercond_package)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(turtlesim REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# action 생성
rosidl_generate_interfaces(${PROJECT_NAME}
  "action/DistTurtle.action"
)

add_executable(dist_turtle_action_server src/dist_turtle_action_server.cpp)

ament_target_dependencies(
  dist_turtle_action_server
  rclcpp
  rclcpp_action
  turtlesim
  geometry_msgs
)

# ⭐ 이거 추가 (핵심)
rosidl_target_interfaces(dist_turtle_action_server
  ${PROJECT_NAME} "rosidl_typesupport_cpp")

install(TARGETS
  dist_turtle_action_server
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()