# ------ Set the basic options for the demo project ------- #
message(STATUS "# Set the basic options for the demo project")

cmake_minimum_required(VERSION 3.20)
project(Demo LANGUAGES CXX)

# ------ Create the test program ------ #
set(MAIN_DIR ${CMAKE_CURRENT_SOURCE_DIR})

set(HEADER_LIST 
	${MAIN_DIR}/../include
	${MAIN_DIR}/../external
)

create_test(
	TARGET_NAME ${PROJECT_NAME}
	SOURCES
		${MAIN_DIR}/main.cpp
	INCLUDE_DIRS ${HEADER_LIST}
	LIBRARIES ReflectionProject LogProject
)

# ------ Set the project options ------ #
include(${CMAKE_SOURCE_DIR}/external/CMake/Project.cmake)
project_options()

# ------ Add the sub modules ------ #
message(STATUS "- Demo : Add the Log project")

set(LOG_DEMO_FILE OFF)
add_subdirectory(${CMAKE_SOURCE_DIR}/external/Log Log)

set(CONTAINER_DEMO_FILE OFF)
add_subdirectory(${CMAKE_SOURCE_DIR}/external/Container Container)
