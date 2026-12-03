cmake_minimum_required(VERSION 3.20)
project(inbetween CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(OpenCV REQUIRED core imgproc videoio highgui)

add_executable(inbetween src/main.cpp src/metrics.cpp)
target_link_libraries(inbetween PRIVATE ${OpenCV_LIBS})
target_compile_options(inbetween PRIVATE -Wall -Wextra)