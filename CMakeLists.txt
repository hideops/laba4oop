cmake_minimum_required(VERSION 3.10)
project(Figures)

set(CMAKE_CXX_STANDARD 20)

enable_testing()

add_executable(main main.cpp figure.cpp)
find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})
add_executable(tests test_figures.cpp figure.cpp)
target_link_libraries(tests ${GTEST_LIBRARIES} pthread)
add_test(NAME FiguresTest COMMAND tests)
