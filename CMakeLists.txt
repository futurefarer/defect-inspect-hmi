cmake_minimum_required(VERSION 3.16)

project(hello_vision LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(OpenCV REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# 共享视觉库
add_library(vision_core STATIC
    src/vision/synthetic_image.cpp
    src/vision/synthetic_image.h
)
target_include_directories(vision_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${OpenCV_INCLUDE_DIRS}
)
target_link_libraries(vision_core PUBLIC ${OpenCV_LIBS})

# 命令行程序
add_executable(hello_vision src/main.cpp)
target_link_libraries(hello_vision PRIVATE vision_core)

# Qt 图形程序（新增）
add_executable(vision_station
    src/app/qt_main.cpp
    src/ui/main_window.cpp
    src/ui/main_window.h
    src/ui/image_converter.cpp
    src/ui/image_converter.h
)
target_link_libraries(vision_station PRIVATE Qt6::Widgets vision_core)

if(NOT MSVC)
    target_compile_options(hello_vision PRIVATE -Wall -Wextra)
    target_compile_options(vision_station PRIVATE -Wall -Wextra)
endif()