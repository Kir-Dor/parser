cmake_minimum_required(VERSION 4.0)
project(ControlWeek1)

set(CMAKE_CXX_STANDARD 20)
find_package(GTest REQUIRED)

add_executable(${PROJECT_NAME} main.cpp)

file(GLOB SRC
    "source/*.h"
)
target_sources(${PROJECT_NAME} PRIVATE ${SRC} test/test.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC source)
target_link_libraries(${PROJECT_NAME} PUBLIC GTest::GTest)