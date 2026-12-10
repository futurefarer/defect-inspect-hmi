cmake_minimum_required(VERSION 3.16)

project(hello_vision LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(OpenCV REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# 命令行程序（保留）
add_executable(hello_vision src/main.cpp)
target_include_directories(hello_vision PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(hello_vision PRIVATE ${OpenCV_LIBS})

# Qt 图形程序（新增）
add_executable(vision_station
    src/app/qt_main.cpp
    src/ui/main_window.cpp
    src/ui/main_window.h
    src/ui/image_converter.cpp
    src/ui/image_converter.h
)
target_include_directories(vision_station PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${OpenCV_INCLUDE_DIRS})
target_link_libraries(vision_station PRIVATE Qt6::Widgets ${OpenCV_LIBS})

if(NOT MSVC)
    target_compile_options(hello_vision PRIVATE -Wall -Wextra)
    target_compile_options(vision_station PRIVATE -Wall -Wextra)
endif()