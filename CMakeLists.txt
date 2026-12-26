cmake_minimum_required(VERSION 3.28)
project(feedHandler
    VERSION 1.0
    DESCRIPTION "Feed handler and order book"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(project_options INTERFACE)
target_include_directories(project_options INTERFACE ${PROJECT_SOURCE_DIR}/include)
target_compile_options(project_options INTERFACE
    -Wall -Wextra -Wpedantic -Werror
    $<$<CONFIG:Debug>:-fsanitize=address,undefined -fno-omit-frame-pointer -g>
    $<$<CONFIG:Release>:-O3 -march=native>
)
# The sanitizers need their runtime linked in as well.
target_link_options(project_options INTERFACE
    $<$<CONFIG:Debug>:-fsanitize=address,undefined>
)

add_executable(itchbook src/main.cpp)
target_link_libraries(itchbook PRIVATE project_options)

add_executable(peek tools/peek.cpp)
target_link_libraries(peek PRIVATE project_options)

add_executable(count_types tools/count_types.cpp)
target_link_libraries(count_types PRIVATE project_options)

include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.17.0
    GIT_SHALLOW    TRUE
    SYSTEM
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/tests/*.cpp)
add_executable(unit_tests ${TEST_SOURCES})
target_link_libraries(unit_tests PRIVATE project_options GTest::gtest_main)
gtest_discover_tests(unit_tests)
