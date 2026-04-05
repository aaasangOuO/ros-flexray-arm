cmake_minimum_required(VERSION 3.16)

project(tsdev_api_examples LANGUAGES CXX)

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
# add_message_files(
#   FILES
#   GetECUReport.msg
#   SteerCmd.msg
#   GpswithHeading.msg
# )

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
# Helpful for IDE tooling (compile_commands.json)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# C++ standard and basic settings
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Path to the prebuilt TSDev base library and headers
set(LIBTSDEVBASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/libTSDevBase" CACHE PATH "Path to libTSDevBase directory (contains .so and usr_inc)")
set(LIBTSDEVBASE_SO  "${LIBTSDEVBASE_DIR}/libTSDevBase.so")
set(LIBTSDEVBASE_INC "${LIBTSDEVBASE_DIR}/usr_inc")

if(NOT EXISTS "${LIBTSDEVBASE_SO}")
    message(FATAL_ERROR "libTSDevBase.so not found at: ${LIBTSDEVBASE_SO}")
endif()
if(NOT EXISTS "${LIBTSDEVBASE_INC}")
    message(FATAL_ERROR "Header directory not found at: ${LIBTSDEVBASE_INC}")
endif()

# Import the prebuilt shared library so CMake can link to it
add_library(TSDevBase SHARED IMPORTED GLOBAL)
set_target_properties(TSDevBase PROPERTIES
    IMPORTED_LOCATION "${LIBTSDEVBASE_SO}"
    INTERFACE_INCLUDE_DIRECTORIES "${LIBTSDEVBASE_INC}"
)

# Threads (matches -lpthread from the manual build command)
find_package(Threads REQUIRED)

# Example binary
add_executable(tsdev_examples
    examples/main.cpp
    examples/can.cpp
)

# Include dirs (redundant with INTERFACE_INCLUDE_DIRECTORIES above, but explicit here)
target_include_directories(tsdev_examples PRIVATE "${LIBTSDEVBASE_INC}")

# Link against the imported lib and pthreads
target_link_libraries(tsdev_examples PRIVATE TSDevBase Threads::Threads)

# Embed a relative rpath so the .so is found next to the repo layout
# This mirrors the manual: -Wl,-rpath,'$ORIGIN/../libTSDevBase'
set_target_properties(tsdev_examples PROPERTIES
    BUILD_RPATH "$ORIGIN/../libTSDevBase"
    INSTALL_RPATH "$ORIGIN/../libTSDevBase"
)

# Helpful output
message(STATUS "TSDev headers: ${LIBTSDEVBASE_INC}")
message(STATUS "TSDev library: ${LIBTSDEVBASE_SO}")
message(STATUS "Binary will look for lib at: $ORIGIN/../libTSDevBase")

# Notes for developers (usage):
#   cmake -S . -B build
#   cmake --build build -j
#   ./build/tsdev_examples
# If you prefer not to rely on rpath, you can run with:
#   LD_LIBRARY_PATH=./libTSDevBase ./build/tsdev_examples
