cmake_minimum_required(VERSION 3.5)

include(cmake/config_vcpkg.cmake)

#==============================================================================
# Project Configuration
#==============================================================================
project(
  tracy_project
  LANGUAGES CXX
  VERSION 1.0.0)

#==============================================================================
# Compiler Configuration
#==============================================================================
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  #   add_compile_options(/W4 /permissive- #   /WX
  #   )
else()
  # Clang/GCC
  #   add_compile_options(
  #     -Wall -Wextra
  #     # -Werror
  #     -pedantic)
endif()

#==============================================================================
# Dependencies
#==============================================================================
find_package(fmt CONFIG REQUIRED)

#==============================================================================
# Project Structure
#==============================================================================
add_subdirectory(tracy)

#==============================================================================
# Main Executable
#==============================================================================
add_executable(${PROJECT_NAME} src/main.cpp tracy/public/TracyClient.cpp)
target_include_directories(${PROJECT_NAME} PRIVATE tracy/public)

# Core dependencies (always included)
target_link_libraries(${PROJECT_NAME} PRIVATE TracyClient fmt::fmt)
target_compile_definitions(${PROJECT_NAME} PRIVATE TRACY_ENABLE)
