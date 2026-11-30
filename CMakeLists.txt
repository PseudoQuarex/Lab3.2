cmake_minimum_required(VERSION 3.16)
project(Lab3MVC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Lab3MVC
    main.cpp
    numbersmodel.h
    numbersmodel.cpp
    widget.h
    widget.cpp
)

target_link_libraries(Lab3MVC PRIVATE Qt6::Widgets)
