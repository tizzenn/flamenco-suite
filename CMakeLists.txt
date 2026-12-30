cmake_minimum_required(VERSION 3.20)
project(FlamencoSuite VERSION 0.1.0 LANGUAGES CXX)

option(FLAMENCO_BUILD_TESTS "Build Flamenco Suite tests" OFF)

add_library(flamenco_core STATIC
    src/PaloCatalog.cpp
    src/PitchTarget.cpp
    src/RhythmTarget.cpp
    src/CorrectionEngine.cpp
)
target_include_directories(flamenco_core PUBLIC include)
target_compile_features(flamenco_core PUBLIC cxx_std_20)
set_target_properties(flamenco_core PROPERTIES POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    target_compile_options(flamenco_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(flamenco_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()

if(FLAMENCO_BUILD_TESTS)
    enable_testing()
    add_executable(flamenco_core_tests tests/CoreTests.cpp)
    target_link_libraries(flamenco_core_tests PRIVATE flamenco_core)
    add_test(NAME flamenco_core_tests COMMAND flamenco_core_tests)
endif()
