cmake_minimum_required(VERSION 3.12.0)
project(mini_chromium LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# compiler options
if(MSVC)
  add_compile_options(/permissive- /utf-8)
  enable_language(ASM_MASM)
else()
  enable_language(ASM)
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
  set(MINI_CHROMIUM_OS_WIN ON)
  set(MINI_CHROMIUM_OS "win")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
  set(MINI_CHROMIUM_OS_MAC ON)
  set(MINI_CHROMIUM_OS_POSIX ON)
  set(MINI_CHROMIUM_OS_APPLE ON)
  set(MINI_CHROMIUM_OS "mac")
elseif(CMAKE_SYSTEM_NAME STREQUAL "LINUX")
  set(MINI_CHROMIUM_OS_LINUX ON)
  set(MINI_CHROMIUM_OS_POSIX ON)
  set(MINI_CHROMIUM_OS "linux")
else()
  message(FATAL_ERROR "Unsupported platform.")
endif()

# mini_chromium options
if(COMPONENT_BUILD)
  set(MINI_CHROMIUM_COMPONENT_BUILD ON)
endif()

set(MINI_CHROMIUM_PROJECT_DIR ${CMAKE_CURRENT_LIST_DIR})
set(MINI_CHROMIUM_SOURCE_DIR ${MINI_CHROMIUM_PROJECT_DIR}/src)
set(MINI_CHROMIUM_SAMPLES_DIR ${MINI_CHROMIUM_PROJECT_DIR}/samples)

# sub projects
add_subdirectory(${MINI_CHROMIUM_SOURCE_DIR}/cr_base)
add_subdirectory(${MINI_CHROMIUM_SOURCE_DIR}/cr_event)
add_subdirectory(${MINI_CHROMIUM_SOURCE_DIR}/cr_mojo)
add_subdirectory(${MINI_CHROMIUM_SOURCE_DIR}/cr_url)
add_subdirectory(${MINI_CHROMIUM_SOURCE_DIR}/cr_net)
if(MINI_CHROMIUM_OS_WIN)
  add_subdirectory(${MINI_CHROMIUM_SOURCE_DIR}/cr_wincore)
endif()

# samples
add_subdirectory(${MINI_CHROMIUM_SAMPLES_DIR}/cr_event)
add_subdirectory(${MINI_CHROMIUM_SAMPLES_DIR}/cr_mojo)