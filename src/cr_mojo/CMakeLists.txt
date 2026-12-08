if (NOT MINI_CHROMIUM_OS OR NOT MINI_CHROMIUM_SOURCE_DIR)
    message(STATUS "MINI_CHROMIUM_OS:${MINI_CHROMIUM_OS}")
    message(STATUS "MINI_CHROMIUM_SOURCE_DIR:${MINI_CHROMIUM_SOURCE_DIR}")
    message(FATAL_ERROR "Please add support for your platform in the root CMakeLists.txt")
endif()

set(CRMOJO_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})
set(CRMOJO_SOURCES 
  ${CRMOJO_SOURCE_DIR}/channel.cc
  ${CRMOJO_SOURCE_DIR}/channel.h
  ${CRMOJO_SOURCE_DIR}/channel.h
  ${CRMOJO_SOURCE_DIR}/connection_params.cc
  ${CRMOJO_SOURCE_DIR}/connection_params.h
  ${CRMOJO_SOURCE_DIR}/mojo_export.h
)
if(MINI_CHROMIUM_OS_WIN)
  set(CRMOJO_SOURCES ${CRMOJO_SOURCES}
    ${CRMOJO_SOURCE_DIR}/channel_win.cc
  )
elseif(MINI_CHROMIUM_OS_MAC)
  set(CRMOJO_SOURCES ${CRMOJO_SOURCES}
    ${CRMOJO_SOURCE_DIR}/channel_mac.cc
  )
elseif(MINI_CHROMIUM_OS_POSIX)
  set(CRMOJO_SOURCES ${CRMOJO_SOURCES}
    ${CRMOJO_SOURCE_DIR}/channel_posix.cc
  )
endif()

# platform
set(CRMOJO_GROUP_SOURCES
  ${CRMOJO_SOURCE_DIR}/platform/named_platform_channel.cc
  ${CRMOJO_SOURCE_DIR}/platform/named_platform_channel.h
  ${CRMOJO_SOURCE_DIR}/platform/platform_channel_endpoint.cc
  ${CRMOJO_SOURCE_DIR}/platform/platform_channel_endpoint.h
  ${CRMOJO_SOURCE_DIR}/platform/platform_channel_server_endpoint.cc
  ${CRMOJO_SOURCE_DIR}/platform/platform_channel_server_endpoint.h
  ${CRMOJO_SOURCE_DIR}/platform/platform_handle.cc
  ${CRMOJO_SOURCE_DIR}/platform/platform_handle.h
)
if(MINI_CHROMIUM_OS_WIN)
  set(CRMOJO_GROUP_SOURCES ${CRMOJO_GROUP_SOURCES}
    ${CRMOJO_SOURCE_DIR}/platform/named_platform_channel_win.cc
  )
elseif(MINI_CHROMIUM_OS_MAC)
  set(CRMOJO_GROUP_SOURCES ${CRMOJO_GROUP_SOURCES}
    ${CRMOJO_SOURCE_DIR}/platform/named_platform_channel_mac.cc
  )
elseif(MINI_CHROMIUM_OS_POSIX)
  set(CRMOJO_GROUP_SOURCES ${CRMOJO_GROUP_SOURCES}
    ${CRMOJO_SOURCE_DIR}/platform/named_platform_channel_posix.cc
  )
endif()
source_group("platform" FILES ${CRMOJO_GROUP_SOURCES})
list(APPEND CRMOJO_SOURCES ${CRMOJO_GROUP_SOURCES})

include_directories(${MINI_CHROMIUM_SOURCE_DIR})

# build target
if (MINI_CHROMIUM_COMPONENT_BUILD)
  add_library(crmojo SHARED ${CRMOJO_SOURCES})
  target_compile_definitions(crmojo PRIVATE 
    MINI_CHROMIUM_COMPONENT_BUILD
    CRMOJO_IMPLEMENTATION)
else()
  add_library(crmojo STATIC ${CRWINCORE_SOURCES})
endif()

# links libraries
target_link_libraries(crmojo PUBLIC crbase crevent)