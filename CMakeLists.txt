set(PROJECT_NAME ReflectionProject)

if (TARGET ${PROJECT_NAME})
    message(STATUS "# ${PROJECT_NAME} target is already defined. Skipping build configuration.")
    
    return()
endif()

cmake_minimum_required(VERSION 3.20)
project(${PROJECT_NAME} LANGUAGES CXX)

# ------ Create the library ------ #
include(${CMAKE_SOURCE_DIR}/external/CMake/Library.cmake)

set(LIBRARY_TYPE "SHARED" CACHE STRING "Build a shared library instead of a static one")

set(MAIN_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(HEADER_DIR ${MAIN_DIR}/include)
set(SOURCE_DIR ${MAIN_DIR}/src)

set(INCLUDE_DIR_LIST
    ${MAIN_DIR}/include
)

set(HEADER_LIST
    ${HEADER_DIR}/Reflection.h
    ${HEADER_DIR}/Utils.h
    ${HEADER_DIR}/Macro.h

    ${HEADER_DIR}/Method/MethodCall.h
    ${HEADER_DIR}/Method/MethodInfo.h
    ${HEADER_DIR}/Method/MethodMacro.h

    ${HEADER_DIR}/Property/ContainerPropertyInfo.h
    ${HEADER_DIR}/Property/PropertyCreator.h
    ${HEADER_DIR}/Property/PropertyInfo.h
    ${HEADER_DIR}/Property/PropertyMacro.h

    ${HEADER_DIR}/Type/TypeCast.h
    ${HEADER_DIR}/Type/TypeInfo.h
    ${HEADER_DIR}/Type/TypeMacro.h
    ${HEADER_DIR}/Type/TypeManager.h
)

set(SOURCE_LIST
    ${SOURCE_DIR}/Utils.cpp

    ${SOURCE_DIR}/Method/MethodInfo.cpp

    ${SOURCE_DIR}/Property/PropertyInfo.cpp

    ${SOURCE_DIR}/Type/TypeCast.cpp
    ${SOURCE_DIR}/Type/TypeInfo.cpp
    ${SOURCE_DIR}/Type/TypeManager.cpp
)

source_group(TREE "${HEADER_DIR}" PREFIX "include" FILES ${HEADER_LIST})
source_group(TREE "${SOURCE_DIR}" PREFIX "src" FILES ${SOURCE_LIST})

create_library(
    LIBRARY_TYPE ${LIBRARY_TYPE}
    TARGET_NAME ${PROJECT_NAME}
    PUBLIC_HEADERS ${HEADER_LIST}
    PRIVATE_SOURCES ${SOURCE_LIST}
)

install_library(
    TARGET_NAME ${PROJECT_NAME}
    INCLUDE_DIRS ${INCLUDE_DIR_LIST}
)

# ------ Set the project options ------ #
include(${CMAKE_SOURCE_DIR}/external/CMake/Project.cmake)

project_options()

# ------ Create the Demofile ------ #
option(REFLECTION_DEMO_FILE "Build the demo file" ON)

if (REFLECTION_DEMO_FILE)
    message(STATUS "# Create the demofile project")

    include(${CMAKE_SOURCE_DIR}/external/CMake/Test.cmake)

    set(DEMOFILE_DIR ${MAIN_DIR}/demofile)
    
    add_subdirectory(${DEMOFILE_DIR})
endif()