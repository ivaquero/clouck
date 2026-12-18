cmake_minimum_required(VERSION 3.16)
project(Clouck VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

qt_standard_project_setup()

add_subdirectory(src)

install(TARGETS Clouck
    RUNTIME DESTINATION bin
    BUNDLE DESTINATION bin
)
