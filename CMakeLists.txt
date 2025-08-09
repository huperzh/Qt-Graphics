cmake_minimum_required(VERSION 3.16)

project(
  Qt-Graphics
  VERSION 0.0.0.1
  LANGUAGES CXX)

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Qt features
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Generate compile_commands.json for better IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Include current directory
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# Set debug postfix
set(CMAKE_DEBUG_POSTFIX d)

# Set default build type if not specified
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  message("Setting build type to 'RelWithDebInfo' as none was specified.")
  set(CMAKE_BUILD_TYPE
      RelWithDebInfo
      CACHE STRING "Choose the type of build." FORCE)
  set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release"
                                               "MinSizeRel" "RelWithDebInfo")
endif()

# Determine platform architecture
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
  set(CURRENT_PLATFORM "-64")
else()
  set(CURRENT_PLATFORM "-32")
endif()

message(STATUS "Current Platform is ${CURRENT_PLATFORM}")

# Set output directories
set(BIN_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin${CURRENT_PLATFORM}/${CMAKE_BUILD_TYPE})
set(LIB_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin${CURRENT_PLATFORM}/${CMAKE_BUILD_TYPE}/libs)

# Set binary output path
set(EXECUTABLE_OUTPUT_PATH ${BIN_OUTPUT_PATH})

# Set library output path
set(LIBRARY_OUTPUT_PATH ${LIB_OUTPUT_PATH})

# Add library path to link directories
link_directories(${LIB_OUTPUT_PATH})

# Include the project root directory
include_directories(${PROJECT_SOURCE_DIR})

# Find required Qt packages
find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui Network Core5Compat)

# Windows specific Qt path (if needed)
if(CMAKE_HOST_WIN32)
  list(APPEND CMAKE_PREFIX_PATH "C:\\Qt\\6.5.0\\msvc2019_64")
endif()

# Optional dependencies
find_package(unofficial-breakpad CONFIG)
if(unofficial-breakpad_FOUND)
  message(STATUS "Found unofficial-breakpad")
endif()

find_package(GIF)
if(GIF_FOUND)
  message(STATUS "Found GIF")
endif()

# Add translation files
set(TS_FILES
    ${PROJECT_SOURCE_DIR}/translations/language.zh_cn.ts
    ${PROJECT_SOURCE_DIR}/translations/language.zh_en.ts)

# Add subdirectories in the same order as in the .pro file
add_subdirectory(utils)
add_subdirectory(3rdparty)
add_subdirectory(graphics)
add_subdirectory(crashhandler)
add_subdirectory(openglgraphics)
add_subdirectory(mainwindow)
add_subdirectory(app)

# Documentation files
file(GLOB DOC_FILES ${PROJECT_SOURCE_DIR}/docs/*.png)
set(DIST_FILES
    ${DOC_FILES}
    ${PROJECT_SOURCE_DIR}/LICENSE
    ${PROJECT_SOURCE_DIR}/README.md)
