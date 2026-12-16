if (NOT MINI_CHROMIUM_OS OR NOT MINI_CHROMIUM_SOURCE_DIR)
    message(STATUS "MINI_CHROMIUM_OS:${MINI_CHROMIUM_OS}")
    message(STATUS "MINI_CHROMIUM_SOURCE_DIR:${MINI_CHROMIUM_SOURCE_DIR}")
    message(FATAL_ERROR "Please add support for your platform in the root CMakeLists.txt")
endif()

set(CRURL_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})
set(CRURL_SOURCES 
  ${CRURL_SOURCE_DIR}/gurl.cc
  ${CRURL_SOURCE_DIR}/gurl.h
  ${CRURL_SOURCE_DIR}/origin.cc
  ${CRURL_SOURCE_DIR}/origin.h
  ${CRURL_SOURCE_DIR}/scheme_host_port.cc
  ${CRURL_SOURCE_DIR}/scheme_host_port.h
  ${CRURL_SOURCE_DIR}/url_canon.cc
  ${CRURL_SOURCE_DIR}/url_canon.h
  ${CRURL_SOURCE_DIR}/url_canon_etc.cc
  ${CRURL_SOURCE_DIR}/url_canon_filesystemurl.cc
  ${CRURL_SOURCE_DIR}/url_canon_fileurl.cc
  ${CRURL_SOURCE_DIR}/url_canon_host.cc
  ${CRURL_SOURCE_DIR}/url_canon_internal.cc
  ${CRURL_SOURCE_DIR}/url_canon_internal.h
  ${CRURL_SOURCE_DIR}/url_canon_ip.cc
  ${CRURL_SOURCE_DIR}/url_canon_ip.h
  ${CRURL_SOURCE_DIR}/url_canon_mailtourl.cc
  ${CRURL_SOURCE_DIR}/url_canon_path.cc
  ${CRURL_SOURCE_DIR}/url_canon_pathurl.cc
  ${CRURL_SOURCE_DIR}/url_canon_query.cc
  ${CRURL_SOURCE_DIR}/url_canon_relative.cc
  ${CRURL_SOURCE_DIR}/url_canon_stdstring.cc
  ${CRURL_SOURCE_DIR}/url_canon_stdstring.h
  ${CRURL_SOURCE_DIR}/url_canon_stdurl.cc
  ${CRURL_SOURCE_DIR}/url_constants.cc
  ${CRURL_SOURCE_DIR}/url_constants.h
  ${CRURL_SOURCE_DIR}/url_export.h
  ${CRURL_SOURCE_DIR}/url_file.h
  ${CRURL_SOURCE_DIR}/url_idna_icu.cc
  ${CRURL_SOURCE_DIR}/url_parse_file.cc
  ${CRURL_SOURCE_DIR}/url_parse_internal.h
  ${CRURL_SOURCE_DIR}/url_util.cc
  ${CRURL_SOURCE_DIR}/url_util.h
  ${CRURL_SOURCE_DIR}/url_util_internal.h
)

# third_party\\mozilla
set(CRURL_GROUP_SOURCES
  ${CRURL_SOURCE_DIR}/third_party/mozilla/url_parse.cc
  ${CRURL_SOURCE_DIR}/third_party/mozilla/url_parse.h
)
source_group("third_party\\mozilla" FILES ${CRURL_GROUP_SOURCES})
list(APPEND CRURL_SOURCES ${CRURL_GROUP_SOURCES})

include_directories(${MINI_CHROMIUM_SOURCE_DIR})

if (MINI_CHROMIUM_COMPONENT_BUILD)
  add_library(crurl SHARED ${CRURL_SOURCES})
  target_compile_definitions(crurl PRIVATE 
    MINI_CHROMIUM_COMPONENT_BUILD
    CRURL_IMPLEMENTATION)
else()
  add_library(crurl STATIC ${CRURL_SOURCES})
endif()

target_link_libraries(crurl PUBLIC crbase)