cmake_minimum_required(VERSION 3.15)
project(logger VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Quill
find_package(quill REQUIRED)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Library source files
set(LOGGER_SOURCES
    src/logger.cpp
)

# Create the logger library
add_library(logger
    ${LOGGER_SOURCES}
)

# Link Quill to the logger library
target_link_libraries(logger
    PUBLIC
        quill::quill
)

# Include directories for public headers
target_include_directories(logger PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Installation rules
install(TARGETS logger
    EXPORT loggerTargets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
    INCLUDES DESTINATION include
)

# Install header files
install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING
    PATTERN "*.h"
    PATTERN "*.hpp"
)

# Install CMake package configuration
install(EXPORT loggerTargets
    FILE loggerTargets.cmake
    NAMESPACE logger::
    DESTINATION lib/cmake/logger
)

# Create a config file for find_package
include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/loggerConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/loggerConfig.cmake
    INSTALL_DESTINATION lib/cmake/logger
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/loggerConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/loggerConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/loggerConfigVersion.cmake
    DESTINATION lib/cmake/logger
)

