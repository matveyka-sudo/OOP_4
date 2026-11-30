cmake_minimum_required(VERSION 3.20)
project(lab_04 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer" OFF)
if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

add_library(figures
    src/figure.cpp
    src/circle.cpp
    src/ellipse.cpp
    src/sector.cpp
    src/figure_array.cpp
)
target_include_directories(figures PUBLIC include)
target_compile_options(figures PRIVATE -Wall -Wextra -Wpedantic)

add_executable(lab_04 src/main.cpp)
target_link_libraries(lab_04 PRIVATE figures)
target_compile_options(lab_04 PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        if(POLICY CMP0135)
            cmake_policy(SET CMP0135 NEW)
        endif()
        FetchContent_Declare(googletest
            URL https://github.com/google/googletest/releases/download/v1.15.2/googletest-1.15.2.tar.gz
            URL_HASH SHA256=7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(figure_tests tests/figure_tests.cpp)
    target_link_libraries(figure_tests PRIVATE figures GTest::gtest_main)
    target_compile_options(figure_tests PRIVATE -Wall -Wextra -Wpedantic)

    include(GoogleTest)
    gtest_discover_tests(figure_tests)
endif()
