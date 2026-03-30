cmake_minimum_required(VERSION 3.10)
project(DslCompiler)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Find Java
find_package(Java REQUIRED)
find_package(JNI REQUIRED)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${JNI_INCLUDE_DIRS})

# Source files
set(SOURCES
    src/lexer.c
    src/parser.c
    src/jni_bridge.c
)

# Create shared library
add_library(dsl_compiler SHARED ${SOURCES})

# Link against JNI
target_link_libraries(dsl_compiler ${JNI_LIBRARIES})

# Set output directory
set_target_properties(dsl_compiler PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../java/src/main/resources/lib"
)

# Platform-specific settings
if(WIN32)
    set_target_properties(dsl_compiler PROPERTIES SUFFIX ".dll")
elseif(APPLE)
    set_target_properties(dsl_compiler PROPERTIES SUFFIX ".dylib")
else()
    set_target_properties(dsl_compiler PROPERTIES SUFFIX ".so")
endif()
