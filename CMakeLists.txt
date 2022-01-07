cmake_minimum_required(VERSION 3.11)

project(dpabc VERSION 0.0.1 DESCRIPTION "Iplementation of dP-ABC (PS-MS) in C, using wrapper library")

# C11
set(CMAKE_C_STANDARD 11)

# Fix for sh.exe in path
set(DCMAKE_SH="CMAKE_SH-NOTFOUND")

# Set folder paths
SET(SRC_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src")
SET(HEADER_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include")
SET(LIB_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lib")
SET(TEST_PATH "${CMAKE_CURRENT_SOURCE_DIR}/test")


# Includes
include_directories(${HEADER_PATH})

# Add libraries' subdirectories
add_subdirectory("${LIB_PATH}/pfecCwrapper")

# Modifying output folders for libs/binaries
set_target_properties(target
PROPERTIES
ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output/lib"
LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output/lib"
RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/output/bin"
)