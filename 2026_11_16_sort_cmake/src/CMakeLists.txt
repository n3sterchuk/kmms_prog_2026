cmake_minimum_required(VERSION 3.16)
project(sort_cmake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_SUPPRESS_REGENERATION true)

# В Windows DLL и исполняемые файлы должны находиться рядом.
if(WIN32)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
endif()

set(BUILD_GMOCK OFF CACHE BOOL "Build GoogleMock" FORCE)
add_subdirectory(../lib/googletest googletest)

enable_testing()
set(SORT_LIB sort)
add_subdirectory(sort)
add_subdirectory(test)
add_subdirectory(benchmark)
