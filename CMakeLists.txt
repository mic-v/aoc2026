cmake_minimum_required(VERSION 4.5.1)
project(aoc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include (CTest)

if(BUILD_TESTING)
	add_subdirectory(tests)
endif()
