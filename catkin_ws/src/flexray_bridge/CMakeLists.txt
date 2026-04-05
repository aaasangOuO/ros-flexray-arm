cmake_minimum_required(VERSION 3.0.2)
project(flexray_bridge)

## 使用 C++14（atomic<double>、线程等在 ARM 下更稳）
#如果工控机不支持14，改回11
add_compile_options(-std=c++14)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  std_msgs
  sensor_msgs
  message_generation
)

###################################
## ROS message / service
###################################
add_message_files(
  FILES
  GetECUReport1.msg
  SteerCmd.msg
  GpswithHeading.msg
)

generate_messages(
  DEPENDENCIES
  std_msgs
  sensor_msgs
)

###################################
## catkin package
###################################
catkin_package(
  CATKIN_DEPENDS
    roscpp
    std_msgs
    sensor_msgs
    message_runtime
)

###################################
## TSDevBase SDK paths (ARM64)
###################################
set(TSDEV_BASE_DIR
  ${PROJECT_SOURCE_DIR}/tsdev_ubuntu20_arm64/libTSDevBase
)

if(NOT EXISTS "${TSDEV_BASE_DIR}/libTSDevBase.so")
    message(FATAL_ERROR "libTSDevBase.so not found at: ${TSDEV_BASE_DIR}/libTSDevBase.so")
endif()
if(NOT EXISTS "${TSDEV_BASE_DIR}/usr_inc")
    message(FATAL_ERROR "Header directory not found at: ${TSDEV_BASE_DIR}/usr_inc")
endif()
# set(TSDEV_BASE_DIR
#   ${PROJECT_SOURCE_DIR}/tsdev_ubuntu20_arm64/libTSDevBase/usr_inc
# )

include_directories(
  include
  ${catkin_INCLUDE_DIRS}
  ${TSDEV_BASE_DIR}/usr_inc
)

add_library(TSDevBase SHARED IMPORTED GLOBAL)
set_target_properties(TSDevBase PROPERTIES
    IMPORTED_LOCATION "${TSDEV_BASE_DIR}/libTSDevBase.so"
    INTERFACE_INCLUDE_DIRECTORIES "${TSDEV_BASE_DIR}/usr_inc"
)

###################################
## Executable
###################################
add_executable(flexray_bridge_node
  src/flexray_bridge_node_arm1.cpp
  src/flexray_init_arm.cpp
)

## 保证 message 在前生成（避免第一次 catkin_make 失败）
add_dependencies(flexray_bridge_node
  ${${PROJECT_NAME}_EXPORTED_TARGETS}
  ${catkin_EXPORTED_TARGETS}
)

###################################
## Link libraries
###################################
target_link_libraries(flexray_bridge_node
  ${catkin_LIBRARIES}
  TSDevBase
  ${TSDEV_BASE_DIR}/libTSDevBase.so
  pthread
)
message(STATUS "$ORIGIN/../../../src/flexray_bridge/tsdev_ubuntu20_arm64/libTSDevBase")


###################################-
## Runtime rpath（关键！）
## 让可执行文件在运行时能找到 libTSDevBase.so
###################################
set_target_properties(flexray_bridge_node PROPERTIES
  BUILD_RPATH "/home/nvidia/flexray_arm/catkin_ws/src/flexray_bridge/tsdev_ubuntu20_arm64/libTSDevBase"
)
