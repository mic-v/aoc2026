cmake_minimum_required(VERSION 4.5.1)

# ---- Tests ----
include(FetchContent)
FetchContent_Declare(
	Catch2
	GIT_REPOSITORY https://github.com/catchorg/Catch2.git
	GIT_TAG v3.8.1
)
FetchContent_MakeAvailable(Catch2)

enable_testing()

add_executable(day4test
	day4tests.cpp
	../day4/day4.cpp
	../day4/day4.h
)

target_include_directories(day4test PRIVATE ${CMAKE_SOURCE_DIR}/day4)
target_link_libraries(day4test PRIVATE Catch2::Catch2WithMain)
target_compile_definitions(day4test PRIVATE AOC_TESTING
	INPUTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/inputs")

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/inputs
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(day4test)
