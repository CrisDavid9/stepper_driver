cmake_minimum_required(VERSION 3.8)
project(stepper_driver)

set(CMAKE_CXX_STANDARD 17)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(controller_interface REQUIRED)
find_package(pluginlib REQUIRED)
find_package(lifecycle_msgs REQUIRED)

# -------------------------
# Hardware plugin
# -------------------------
add_library(stepper_hardware SHARED
  src/stepper_driver.cpp
)

target_include_directories(stepper_hardware PUBLIC include)

ament_target_dependencies(stepper_hardware
  rclcpp
  rclcpp_lifecycle
  hardware_interface
  pluginlib
)

pluginlib_export_plugin_description_file(hardware_interface stepper_driver_plugins.xml)

target_link_libraries(stepper_hardware serial)

# -------------------------
# Controller plugin
# -------------------------
add_library(stepper_controller SHARED
  src/stepper_controller.cpp
)

target_include_directories(stepper_controller PUBLIC include)

ament_target_dependencies(stepper_controller
  rclcpp
  controller_interface
  pluginlib
)

pluginlib_export_plugin_description_file(controller_interface stepper_driver_plugins.xml)

# -------------------------
# Install
# -------------------------
install(TARGETS
  stepper_hardware
  stepper_controller
  DESTINATION lib
)

install(DIRECTORY include/
  DESTINATION include
)

install(FILES stepper_driver_plugins.xml
  DESTINATION share/${PROJECT_NAME}
)

ament_package()