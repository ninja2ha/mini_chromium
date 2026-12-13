if (NOT MINI_CHROMIUM_OS OR NOT MINI_CHROMIUM_SOURCE_DIR)
    message(STATUS "MINI_CHROMIUM_OS:${MINI_CHROMIUM_OS}")
    message(STATUS "MINI_CHROMIUM_SOURCE_DIR:${MINI_CHROMIUM_SOURCE_DIR}")
    message(FATAL_ERROR "Please add support for your platform in the root CMakeLists.txt")
endif()

set(CRMOJO_SAMPLE_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})

include_directories(${MINI_CHROMIUM_SOURCE_DIR})

add_executable(sample_crmojo ${CRMOJO_SAMPLE_SOURCE_DIR}/main.cc)
target_link_libraries(sample_crmojo PRIVATE crbase crevent crmojo)
if (MINI_CHROMIUM_COMPONENT_BUILD)
  target_compile_definitions(sample_crmojo PRIVATE MINI_CHROMIUM_COMPONENT_BUILD)
endif()

