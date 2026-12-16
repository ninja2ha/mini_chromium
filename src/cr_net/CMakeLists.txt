if (NOT MINI_CHROMIUM_OS OR NOT MINI_CHROMIUM_SOURCE_DIR)
    message(STATUS "MINI_CHROMIUM_OS:${MINI_CHROMIUM_OS}")
    message(STATUS "MINI_CHROMIUM_SOURCE_DIR:${MINI_CHROMIUM_SOURCE_DIR}")
    message(FATAL_ERROR "Please add support for your platform in the root CMakeLists.txt")
endif()

set(CRNET_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})
set(CRNET_SOURCES 
#  ${CRNET_SOURCE_DIR}/wincore_export.h
)

# base
set(CRNET_GROUP_SOURCES
  ${CRNET_SOURCE_DIR}/base/address_list.cc
  ${CRNET_SOURCE_DIR}/base/address_list.h
  ${CRNET_SOURCE_DIR}/base/completion_callback.h
  ${CRNET_SOURCE_DIR}/base/net_error_list.h
  ${CRNET_SOURCE_DIR}/base/net_errors.cc
  ${CRNET_SOURCE_DIR}/base/net_errors.h
  ${CRNET_SOURCE_DIR}/base/net_export.h
  ${CRNET_SOURCE_DIR}/base/sockaddr_storage.cc
  ${CRNET_SOURCE_DIR}/base/sockaddr_storage.h
  ${CRNET_SOURCE_DIR}/base/sys_addrinfo.h
)
source_group("base" FILES ${CRNET_GROUP_SOURCES})
list(APPEND CRNET_SOURCES ${CRNET_GROUP_SOURCES})

# base//win
if(MINI_CHROMIUM_OS_WIN)
  set(CRNET_GROUP_SOURCES
    ${CRNET_SOURCE_DIR}/base/win/net_errors_win.cc
    ${CRNET_SOURCE_DIR}/base/win/winsock_init.cc
    ${CRNET_SOURCE_DIR}/base/win/winsock_init.h
    ${CRNET_SOURCE_DIR}/base/win/winsock_util.cc
    ${CRNET_SOURCE_DIR}/base/win/winsock_util.h
  )
  source_group("base\\win" FILES ${CRNET_GROUP_SOURCES})
  list(APPEND CRNET_SOURCES ${CRNET_GROUP_SOURCES})
# base//posix
elseif(MINI_CHROMIUM_OS_POSIX)
  set(CRNET_GROUP_SOURCES
    ${CRNET_SOURCE_DIR}/base/posix/net_errors_posix.cc
  )
  source_group("base\\posix" FILES ${CRNET_GROUP_SOURCES})
  list(APPEND CRNET_SOURCES ${CRNET_GROUP_SOURCES})
endif()

# socket
set(CRNET_GROUP_SOURCES
  ${CRNET_SOURCE_DIR}/socket/connection_attempts.h
  ${CRNET_SOURCE_DIR}/socket/datagram_client_socket.h
  ${CRNET_SOURCE_DIR}/socket/datagram_server_socket.h
  ${CRNET_SOURCE_DIR}/socket/datagram_socket.h
  ${CRNET_SOURCE_DIR}/socket/diff_serv_code_point.h
  ${CRNET_SOURCE_DIR}/socket/socket.cc
  ${CRNET_SOURCE_DIR}/socket/socket.h
  ${CRNET_SOURCE_DIR}/socket/socket_descriptor.cc
  ${CRNET_SOURCE_DIR}/socket/socket_descriptor.h
  ${CRNET_SOURCE_DIR}/socket/socket_options.cc
  ${CRNET_SOURCE_DIR}/socket/socket_options.h
  ${CRNET_SOURCE_DIR}/socket/stream_client_socket.cc
  ${CRNET_SOURCE_DIR}/socket/stream_client_socket.h
  ${CRNET_SOURCE_DIR}/socket/stream_server_socket.cc
  ${CRNET_SOURCE_DIR}/socket/stream_server_socket.h
  ${CRNET_SOURCE_DIR}/socket/tcp_client_socket.cc
  ${CRNET_SOURCE_DIR}/socket/tcp_client_socket.h
  ${CRNET_SOURCE_DIR}/socket/tcp_server_socket.cc
  ${CRNET_SOURCE_DIR}/socket/tcp_server_socket.h
  ${CRNET_SOURCE_DIR}/socket/tcp_socket.h
  ${CRNET_SOURCE_DIR}/socket/udp_client_socket.cc
  ${CRNET_SOURCE_DIR}/socket/udp_client_socket.h
  ${CRNET_SOURCE_DIR}/socket/udp_server_socket.cc
  ${CRNET_SOURCE_DIR}/socket/udp_server_socket.h
  ${CRNET_SOURCE_DIR}/socket/udp_socket.h
)
source_group("socket" FILES ${CRNET_GROUP_SOURCES})
list(APPEND CRNET_SOURCES ${CRNET_GROUP_SOURCES})

# socket//win
if(MINI_CHROMIUM_OS_WIN)
  set(CRNET_GROUP_SOURCES
    ${CRNET_SOURCE_DIR}/socket/win/tcp_socket_win.cc
    ${CRNET_SOURCE_DIR}/socket/win/tcp_socket_win.h
    ${CRNET_SOURCE_DIR}/socket/win/udp_socket_win.cc
    ${CRNET_SOURCE_DIR}/socket/win/udp_socket_win.h
  )
  source_group("socket\\win" FILES ${CRNET_GROUP_SOURCES})
  list(APPEND CRNET_SOURCES ${CRNET_GROUP_SOURCES})
# socket//posix
elseif(MINI_CHROMIUM_OS_POSIX)
  set(CRNET_GROUP_SOURCES
    ${CRNET_SOURCE_DIR}/socket/posix/socket_posix.cc
    ${CRNET_SOURCE_DIR}/socket/posix/socket_posix.h
    ${CRNET_SOURCE_DIR}/socket/posix/tcp_socket_posix.cc
    ${CRNET_SOURCE_DIR}/socket/posix/tcp_socket_posix.h
    ${CRNET_SOURCE_DIR}/socket/posix/udp_socket_posix.cc
    ${CRNET_SOURCE_DIR}/socket/posix/udp_socket_posix.h
  )
  source_group("socket\\posix" FILES ${CRNET_GROUP_SOURCES})
  list(APPEND CRNET_SOURCES ${CRNET_GROUP_SOURCES})
endif()

# network
set(CRNET_GROUP_SOURCES
  ${CRNET_SOURCE_DIR}/network/network_activity_monitor.cc
  ${CRNET_SOURCE_DIR}/network/network_activity_monitor.h
)
source_group("network" FILES ${CRNET_GROUP_SOURCES})
list(APPEND CRNET_SOURCES ${CRNET_GROUP_SOURCES})

include_directories(${MINI_CHROMIUM_SOURCE_DIR})

if (MINI_CHROMIUM_COMPONENT_BUILD)
  add_library(crnet SHARED ${CRNET_SOURCES})
  target_compile_definitions(crnet PRIVATE 
    MINI_CHROMIUM_COMPONENT_BUILD
    CRNET_IMPLEMENTATION)
else()
  add_library(crnet STATIC ${CRNET_SOURCES})
endif()

# win - dependencies
if (MINI_CHROMIUM_OS_WIN)
  set(CRNET_LINK_LIBRARIES "ws2_32")
# apple - dependencies
elseif (MINI_CHROMIUM_OS_APPLE)
endif()
target_link_libraries(crnet PUBLIC ${CRNET_LINK_LIBRARIES} crbase crevent)