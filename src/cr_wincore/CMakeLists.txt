if (NOT MINI_CHROMIUM_OS OR NOT MINI_CHROMIUM_SOURCE_DIR)
    message(STATUS "MINI_CHROMIUM_OS:${MINI_CHROMIUM_OS}")
    message(STATUS "MINI_CHROMIUM_SOURCE_DIR:${MINI_CHROMIUM_SOURCE_DIR}")
    message(FATAL_ERROR "Please add support for your platform in the root CMakeLists.txt")
endif()

set(CRWINCORE_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})
set(CRWINCORE_SOURCES 
  ${CRWINCORE_SOURCE_DIR}/hook.cc
  ${CRWINCORE_SOURCE_DIR}/hook.h
  ${CRWINCORE_SOURCE_DIR}/wincore_export.h
)

# third_party\\minhook
set(CRBASE_GROUP_SOURCES
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/buffer.c
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/buffer.h
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/minhook.c
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/minhook.h
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/trampoline.c
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/trampoline.h
)
source_group("third_party\\minhook" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRWINCORE_SOURCES ${CRBASE_GROUP_SOURCES})

# third_party\\minhook\\hde
set(CRBASE_GROUP_SOURCES
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/hde/hde32.c
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/hde/hde32.h
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/hde/hde64.c
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/hde/hde64.h
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/hde/pstdint.h
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/hde/table32.h
  ${CRWINCORE_SOURCE_DIR}/third_party/minhook/src/hde/table64.h
)
source_group("third_party\\minhook\\hde" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRWINCORE_SOURCES ${CRBASE_GROUP_SOURCES})

include_directories(${MINI_CHROMIUM_SOURCE_DIR})

if (MINI_CHROMIUM_COMPONENT_BUILD)
  add_library(crwincore SHARED ${CRWINCORE_SOURCES})
  target_compile_definitions(crwincore PRIVATE 
    MINI_CHROMIUM_COMPONENT_BUILD
    CRWINCORE_IMPLEMENTATION)
else()
  add_library(crwincore STATIC ${CRWINCORE_SOURCES})
endif()

# win - dependencies
##if (MINI_CHROMIUM_OS_WIN)
##  set(CRBASE_LINK_LIBRARIES ${CRBASE_LINK_LIBRARIES}
##    "winmm"
##  )
### apple - dependencies
##elseif (MINI_CHROMIUM_OS_APPLE)
##  find_library(FRAMEWORK_FOUNDATION Foundation REQUIRED)
##  find_library(FRAMEWORK_CORE_FOUNDATION CoreFoundation REQUIRED)
##  set(CRBASE_LINK_LIBRARIES ${CRBASE_LINK_LIBRARIES}
##    ${FRAMEWORK_FOUNDATION}
##    ${FRAMEWORK_CORE_FOUNDATION}
##  )
##endif()
target_link_libraries(crwincore PUBLIC crbase)