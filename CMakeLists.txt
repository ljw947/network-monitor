cmake_minimum_required(VERSION 3.15)
project(NetworkMonitor VERSION 0.1.0 LANGUAGES CXX)

# Basic compilation settings
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to Release if not specified
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the build type." FORCE)
endif()

# Options
option(ENABLE_SANITIZERS "Enable Address/Undefined sanitizers (Debug only)" OFF)
option(BUILD_TESTING "Build tests" ON)

# Collect sources
file(GLOB_RECURSE NETWORK_MONITOR_SOURCES CONFIGURE_DEPENDS
         "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc"
         "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

if(NOT NETWORK_MONITOR_SOURCES)
    message(STATUS "No sources found in src/ - create src/main.cpp or set sources manually.")
endif()

add_executable(NetworkMonitor ${NETWORK_MONITOR_SOURCES})

# Include directories
target_include_directories(NetworkMonitor
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Platform / compiler warnings
if(MSVC)
    target_compile_options(NetworkMonitor PRIVATE /W4 /permissive-)
else()
    target_compile_options(NetworkMonitor PRIVATE -Wall -Wextra -Wpedantic)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_compile_options(NetworkMonitor PRIVATE -Wdeprecated-register)
    endif()
endif()

# Link threads
find_package(Threads REQUIRED)
target_link_libraries(NetworkMonitor PRIVATE Threads::Threads)

# Sanitizers (only enable for non-release builds)
if(ENABLE_SANITIZERS AND CMAKE_BUILD_TYPE MATCHES "Debug")
    if(NOT MSVC)
        target_compile_options(NetworkMonitor PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(NetworkMonitor PRIVATE -fsanitize=address,undefined)
    else()
        message(WARNING "Sanitizers are not supported on MSVC via this script.")
    endif()
endif()

# Install rules
install(TARGETS NetworkMonitor
    RUNTIME DESTINATION bin
)

# Testing support (basic)
if(BUILD_TESTING)
    enable_testing()
    # Add your tests under tests/ and use add_subdirectory(tests) to pick them up.
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
        add_subdirectory(tests)
    endif()
endif()

# Helpful summary
message(STATUS "Project: ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Sources: ${NETWORK_MONITOR_SOURCES}")