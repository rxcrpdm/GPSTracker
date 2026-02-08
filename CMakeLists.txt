cmake_minimum_required(VERSION 3.16)
project(GPSTracker)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets SerialPort)

add_executable(GPSTracker
    src/main.cpp
    src/GPSWindow.cpp
    src/GPSWindow.h
    src/GPSTracker.cpp
    src/GPSTracker.h
    src/KalmanFilter.cpp
    src/KalmanFilter.h
)

target_link_libraries(GPSTracker
    Qt6::Widgets
    Qt6::SerialPort
    avformat avcodec avutil swscale swresample
)

