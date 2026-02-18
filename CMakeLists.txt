cmake_minimum_required(VERSION 3.16)
project(QtAdaptiveFramework LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(QtAdaptiveFramework
    src/main.cpp
    src/AdaptiveScaleManager.cpp
    src/MainWindow.cpp
)

target_include_directories(QtAdaptiveFramework PRIVATE include)

target_link_libraries(QtAdaptiveFramework PRIVATE Qt6::Widgets)
