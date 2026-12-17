if (NOT MINI_CHROMIUM_OS OR NOT MINI_CHROMIUM_SOURCE_DIR)
    message(STATUS "MINI_CHROMIUM_OS:${MINI_CHROMIUM_OS}")
    message(STATUS "MINI_CHROMIUM_SOURCE_DIR:${MINI_CHROMIUM_SOURCE_DIR}")
    message(FATAL_ERROR "Please add support for your platform in the root CMakeLists.txt")
endif()

set(CRBASE_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})
set(CRBASE_SOURCES 
  ${CRBASE_SOURCE_DIR}/at_exit.cc
  ${CRBASE_SOURCE_DIR}/at_exit.h
  ${CRBASE_SOURCE_DIR}/auto_reset.h
  ${CRBASE_SOURCE_DIR}/base_export.h
  ${CRBASE_SOURCE_DIR}/bit_cast.h
  ${CRBASE_SOURCE_DIR}/byte_order.h
  ${CRBASE_SOURCE_DIR}/byte_size.cc
  ${CRBASE_SOURCE_DIR}/byte_size.h
  ${CRBASE_SOURCE_DIR}/command_line.cc
  ${CRBASE_SOURCE_DIR}/command_line.h
  ${CRBASE_SOURCE_DIR}/compiler_platform.h
  ${CRBASE_SOURCE_DIR}/compiler_specific.h
  ${CRBASE_SOURCE_DIR}/environment.cc
  ${CRBASE_SOURCE_DIR}/environment.h
  ${CRBASE_SOURCE_DIR}/location.cc
  ${CRBASE_SOURCE_DIR}/location.h
  ${CRBASE_SOURCE_DIR}/stl_util.h
  ${CRBASE_SOURCE_DIR}/value_iterators.cc
  ${CRBASE_SOURCE_DIR}/value_iterators.h
  ${CRBASE_SOURCE_DIR}/values.cc
  ${CRBASE_SOURCE_DIR}/values.h
  ${CRBASE_SOURCE_DIR}/version.cc
  ${CRBASE_SOURCE_DIR}/version.h
)

# atomic
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/atomic/atomic_sequence_num.h
  ${CRBASE_SOURCE_DIR}/atomic/atomicops.h
  ${CRBASE_SOURCE_DIR}/atomic/atomicops_internals_atomicword_compat.h
  ${CRBASE_SOURCE_DIR}/atomic/atomicops_internals_portable.h
)
source_group("atomic" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# buffer
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/buffer/byte_buffer.cc
  ${CRBASE_SOURCE_DIR}/buffer/byte_buffer.h
  ${CRBASE_SOURCE_DIR}/buffer/pickle.cc
  ${CRBASE_SOURCE_DIR}/buffer/pickle.h
)
source_group("buffer" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# buffer\\internal
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/buffer/internal/buffer.h
)
source_group("buffer\\internal" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# containers
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/containers/buffer_iterator.h
  ${CRBASE_SOURCE_DIR}/containers/circular_deque.h
  ${CRBASE_SOURCE_DIR}/containers/flat_map.h
  ${CRBASE_SOURCE_DIR}/containers/flat_set.h
  ${CRBASE_SOURCE_DIR}/containers/flat_tree.h
  ${CRBASE_SOURCE_DIR}/containers/heap_array.h
  ${CRBASE_SOURCE_DIR}/containers/optional.h
  ${CRBASE_SOURCE_DIR}/containers/queue.h
  ${CRBASE_SOURCE_DIR}/containers/span.h
  ${CRBASE_SOURCE_DIR}/containers/stack.h
)
source_group("containers" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# containers\\internal
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/containers/internal/checked_iterators.h
  ${CRBASE_SOURCE_DIR}/containers/internal/checked_range.h
  ${CRBASE_SOURCE_DIR}/containers/internal/contiguous_iterator.h
  ${CRBASE_SOURCE_DIR}/containers/internal/vector_buffer.h
)
source_group("containers\\internal" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# debug
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/debug/alias.cc
  ${CRBASE_SOURCE_DIR}/debug/alias.h
  ${CRBASE_SOURCE_DIR}/debug/immediate_crash.cc
  ${CRBASE_SOURCE_DIR}/debug/immediate_crash.h
)
source_group("debug" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# files
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/files/file_enumerator.cc
  ${CRBASE_SOURCE_DIR}/files/file_enumerator.h
  ${CRBASE_SOURCE_DIR}/files/file_path_constants.cc
  ${CRBASE_SOURCE_DIR}/files/file_path.cc
  ${CRBASE_SOURCE_DIR}/files/file_path.h
  ${CRBASE_SOURCE_DIR}/files/file_util.cc
  ${CRBASE_SOURCE_DIR}/files/file_util.h
  ${CRBASE_SOURCE_DIR}/files/file.cc
  ${CRBASE_SOURCE_DIR}/files/file.h
  ${CRBASE_SOURCE_DIR}/files/platform_file.h
  ${CRBASE_SOURCE_DIR}/files/scoped_file.cc
  ${CRBASE_SOURCE_DIR}/files/scoped_file.h
)
source_group("files" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# files\\win
if(MINI_CHROMIUM_OS_WIN)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/files/win/file_enumerator_win.cc
    ${CRBASE_SOURCE_DIR}/files/win/file_util_win.cc
    ${CRBASE_SOURCE_DIR}/files/win/file_win.cc
  )
  source_group("files\\win" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
# files\\posix
elseif(MINI_CHROMIUM_OS_POSIX)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/files/posix/dir_reader_fallback.h
    ${CRBASE_SOURCE_DIR}/files/posix/dir_reader_linux.h
    ${CRBASE_SOURCE_DIR}/files/posix/dir_reader_posix.h
    ${CRBASE_SOURCE_DIR}/files/posix/file_enumerator_posix.cc
    ${CRBASE_SOURCE_DIR}/files/posix/file_posix.cc
    ${CRBASE_SOURCE_DIR}/files/posix/file_util_posix.cc
  )

  if(MINI_CHROMIUM_OS_APPLE)
    set(CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
      ${CRBASE_SOURCE_DIR}/files/posix/file_util_apple.mm
    )
  elseif(MINI_CHROMIUM_OS_LINUX)
    set(CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
      ${CRBASE_SOURCE_DIR}/files/posix/file_util_linux.cc
    )
  endif()

  source_group("files\\posix" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# functional
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/functional/bind.h
  ${CRBASE_SOURCE_DIR}/functional/bind_internal.h
  ${CRBASE_SOURCE_DIR}/functional/callback.h
  ${CRBASE_SOURCE_DIR}/functional/callback_forward.h
  ${CRBASE_SOURCE_DIR}/functional/callback_helpers.cc
  ${CRBASE_SOURCE_DIR}/functional/callback_helpers.h
  ${CRBASE_SOURCE_DIR}/functional/callback_internal.cc
  ${CRBASE_SOURCE_DIR}/functional/callback_internal.h
  ${CRBASE_SOURCE_DIR}/functional/cancelable_callback.h
)
source_group("functional" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# internal
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/internal/template_util.h
)
source_group("functional" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# hash
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/hash/hash.cc
  ${CRBASE_SOURCE_DIR}/hash/hash.h
)
source_group("hash" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# json
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/json/json_reader.cc
  ${CRBASE_SOURCE_DIR}/json/json_reader.h
  ${CRBASE_SOURCE_DIR}/json/json_writer.cc
  ${CRBASE_SOURCE_DIR}/json/json_writer.h
)
source_group("json" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# json\\internal
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/json/internal/json_common.h
  ${CRBASE_SOURCE_DIR}/json/internal/json_parser.cc
  ${CRBASE_SOURCE_DIR}/json/internal/json_parser.h
  ${CRBASE_SOURCE_DIR}/json/internal/string_escape.cc
  ${CRBASE_SOURCE_DIR}/json/internal/string_escape.h
)
source_group("json\\internal" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# logging
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/logging/logging.cc
  ${CRBASE_SOURCE_DIR}/logging/logging.h
  ${CRBASE_SOURCE_DIR}/logging/logging_strerror.cc
  ${CRBASE_SOURCE_DIR}/logging/logging_strerror.h
  ${CRBASE_SOURCE_DIR}/logging/logging_types.h
)
source_group("logging" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# logging\\apple
if(MINI_CHROMIUM_OS_APPLE)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/logging/apple/logging_apple.mm
    ${CRBASE_SOURCE_DIR}/logging/apple/logging_apple.h
    ${CRBASE_SOURCE_DIR}/logging/apple/logging_strerror_apple.mm
  )
  source_group("logging\\apple" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# memory
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/memory/aligned_memory.cc
  ${CRBASE_SOURCE_DIR}/memory/aligned_memory.h
  ${CRBASE_SOURCE_DIR}/memory/no_destructor.h
  ${CRBASE_SOURCE_DIR}/memory/ptr_util.cc
  ${CRBASE_SOURCE_DIR}/memory/ptr_util.h
  ${CRBASE_SOURCE_DIR}/memory/ref_counted.cc
  ${CRBASE_SOURCE_DIR}/memory/ref_counted.h
  ${CRBASE_SOURCE_DIR}/memory/ref_ptr.h
  ${CRBASE_SOURCE_DIR}/memory/singleton.h
  ${CRBASE_SOURCE_DIR}/memory/weak_ptr.cc
  ${CRBASE_SOURCE_DIR}/memory/weak_ptr.h
)
source_group("memory" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# memory\\internal
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/memory/internal/lazy_instance_helpers.cc
  ${CRBASE_SOURCE_DIR}/memory/internal/lazy_instance_helpers.h
)
source_group("memory\\internal" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# version_info
if(MINI_CHROMIUM_OS_WIN)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/version_info/file_version_info.h
    ${CRBASE_SOURCE_DIR}/version_info/file_version_info_win.cc
    ${CRBASE_SOURCE_DIR}/version_info/file_version_info_win.h
  )
  source_group("version_info" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
elseif(MINI_CHROMIUM_OS_APPLE)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/version_info/file_version_info.h
    ${CRBASE_SOURCE_DIR}/version_info/file_version_info_apple.mm
    ${CRBASE_SOURCE_DIR}/version_info/file_version_info_apple.h
  )
  source_group("version_info" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# net
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/net/address_family.cc
  ${CRBASE_SOURCE_DIR}/net/address_family.h
  ${CRBASE_SOURCE_DIR}/net/ip_address.cc
  ${CRBASE_SOURCE_DIR}/net/ip_address.h
  ${CRBASE_SOURCE_DIR}/net/ip_endpoint.cc
  ${CRBASE_SOURCE_DIR}/net/ip_endpoint.h
)
source_group("net" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# net\\internal
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/net/internal/ip_number_conversion.cc
  ${CRBASE_SOURCE_DIR}/net/internal/ip_number_conversion.h
  ${CRBASE_SOURCE_DIR}/net/internal/parse_number.cc
  ${CRBASE_SOURCE_DIR}/net/internal/parse_number.h
)
source_group("net\\internal" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# numerics
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/numerics/bits.h
  ${CRBASE_SOURCE_DIR}/numerics/checked_math.h
  ${CRBASE_SOURCE_DIR}/numerics/clamped_math.h
  ${CRBASE_SOURCE_DIR}/numerics/ranges.h
  ${CRBASE_SOURCE_DIR}/numerics/safe_conversions.h
  ${CRBASE_SOURCE_DIR}/numerics/safe_math.h
)
source_group("numerics" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# numerics\\internal
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/numerics/internal/checked_math_impl.h
  ${CRBASE_SOURCE_DIR}/numerics/internal/clamped_math_impl.h
  ${CRBASE_SOURCE_DIR}/numerics/internal/safe_conversions_arm_impl.h
  ${CRBASE_SOURCE_DIR}/numerics/internal/safe_conversions_impl.h
  ${CRBASE_SOURCE_DIR}/numerics/internal/safe_math_arm_impl.h
  ${CRBASE_SOURCE_DIR}/numerics/internal/safe_math_clang_gcc_impl.h
  ${CRBASE_SOURCE_DIR}/numerics/internal/safe_math_shared_impl.h
)
source_group("numerics\\internal" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# platform\\win
if (MINI_CHROMIUM_OS_WIN)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/platform/win/com/scoped_bstr.cc
    ${CRBASE_SOURCE_DIR}/platform/win/com/scoped_bstr.h
    ${CRBASE_SOURCE_DIR}/platform/win/com/scoped_co_mem.h
    ${CRBASE_SOURCE_DIR}/platform/win/com/scoped_com_initializer.h
    ${CRBASE_SOURCE_DIR}/platform/win/com/scoped_comptr.h
    ${CRBASE_SOURCE_DIR}/platform/win/com/scoped_propvariant.h
    ${CRBASE_SOURCE_DIR}/platform/win/com/scoped_variant.cc
    ${CRBASE_SOURCE_DIR}/platform/win/com/scoped_variant.h
    ${CRBASE_SOURCE_DIR}/platform/win/registry.cc
    ${CRBASE_SOURCE_DIR}/platform/win/registry.h
    ${CRBASE_SOURCE_DIR}/platform/win/resource_util.cc
    ${CRBASE_SOURCE_DIR}/platform/win/resource_util.h
    ${CRBASE_SOURCE_DIR}/platform/win/scoped_handle.cc
    ${CRBASE_SOURCE_DIR}/platform/win/scoped_handle.h
    ${CRBASE_SOURCE_DIR}/platform/win/scoped_process_information.cc
    ${CRBASE_SOURCE_DIR}/platform/win/scoped_process_information.h
    ${CRBASE_SOURCE_DIR}/platform/win/startup_information.cc
    ${CRBASE_SOURCE_DIR}/platform/win/startup_information.h
    ${CRBASE_SOURCE_DIR}/platform/win/win_util.cc
    ${CRBASE_SOURCE_DIR}/platform/win/win_util.h
    ${CRBASE_SOURCE_DIR}/platform/win/windows_full.h
    ${CRBASE_SOURCE_DIR}/platform/win/windows_types.h
    ${CRBASE_SOURCE_DIR}/platform/win/windows_version.cc
    ${CRBASE_SOURCE_DIR}/platform/win/windows_version.h
  )
source_group("platform\\win" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# platform\\apple
elseif(MINI_CHROMIUM_OS_APPLE)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/platform/apple/bundle_locations.h
    ${CRBASE_SOURCE_DIR}/platform/apple/bundle_locations.mm
    ${CRBASE_SOURCE_DIR}/platform/apple/dispatch_source_mach.cc
    ${CRBASE_SOURCE_DIR}/platform/apple/dispatch_source_mach.h
    ${CRBASE_SOURCE_DIR}/platform/apple/foundation_util.h
    ${CRBASE_SOURCE_DIR}/platform/apple/foundation_util.mm
    ${CRBASE_SOURCE_DIR}/platform/apple/mac_util.h
    ${CRBASE_SOURCE_DIR}/platform/apple/mac_util.mm
    ${CRBASE_SOURCE_DIR}/platform/apple/mach_port_rendezvous.cc
    ${CRBASE_SOURCE_DIR}/platform/apple/mach_port_rendezvous.h
    ${CRBASE_SOURCE_DIR}/platform/apple/scoped_cftyperef.h
    ${CRBASE_SOURCE_DIR}/platform/apple/scoped_dispatch_object.h
    ${CRBASE_SOURCE_DIR}/platform/apple/scoped_mach_msg_destroy.h
    ${CRBASE_SOURCE_DIR}/platform/apple/scoped_mach_port.cc
    ${CRBASE_SOURCE_DIR}/platform/apple/scoped_mach_port.h
    ${CRBASE_SOURCE_DIR}/platform/apple/scoped_nsautorelease_pool.h
    ${CRBASE_SOURCE_DIR}/platform/apple/scoped_nsautorelease_pool.mm
    ${CRBASE_SOURCE_DIR}/platform/apple/scoped_typeref.h
  )
source_group("platform\\apple" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# platform\\linux
elseif(MINI_CHROMIUM_OS_LINUX)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/platform/posix/can_lower_nice_to.cc
    ${CRBASE_SOURCE_DIR}/platform/posix/can_lower_nice_to.h
  )
  source_group("platform\\apple" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# platform\\common
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/platform/posix/eintr_wrapper.h
)
source_group("platform\\posix" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# process
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/process/kill.cc
  ${CRBASE_SOURCE_DIR}/process/kill.h
  ${CRBASE_SOURCE_DIR}/process/launch.cc
  ${CRBASE_SOURCE_DIR}/process/launch.h
  ${CRBASE_SOURCE_DIR}/process/process.h
  ${CRBASE_SOURCE_DIR}/process/process_handle.cc
  ${CRBASE_SOURCE_DIR}/process/process_handle.h
  ${CRBASE_SOURCE_DIR}/process/process_iterator.cc
  ${CRBASE_SOURCE_DIR}/process/process_iterator.h
)
source_group("process" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# process\\win
if (MINI_CHROMIUM_OS_WIN)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/process/win/kill_win.cc
    ${CRBASE_SOURCE_DIR}/process/win/launch_win.cc
    ${CRBASE_SOURCE_DIR}/process/win/process_handle_win.cc
    ${CRBASE_SOURCE_DIR}/process/win/process_iterator_win.cc
    ${CRBASE_SOURCE_DIR}/process/win/process_win.cc
  )
  source_group("process\\win" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# process\\posix
if (MINI_CHROMIUM_OS_POSIX)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/process/posix/kill_posix.cc
    ${CRBASE_SOURCE_DIR}/process/posix/process_handle_posix.cc
    ${CRBASE_SOURCE_DIR}/process/posix/process_posix.cc
  )

  if(MINI_CHROMIUM_OS_APPLE)
    set(CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
      ${CRBASE_SOURCE_DIR}/process/posix/kill_apple.cc
      ${CRBASE_SOURCE_DIR}/process/posix/launch_apple.cc
      ${CRBASE_SOURCE_DIR}/process/posix/process_apple.cc
      ${CRBASE_SOURCE_DIR}/process/posix/process_handle_apple.cc
      ${CRBASE_SOURCE_DIR}/process/posix/process_iterator_apple.cc
	)
  elseif(MINI_CHROMIUM_OS_LINUX)
    set(CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
      ${CRBASE_SOURCE_DIR}/process/posix/internal_linux.cc
      ${CRBASE_SOURCE_DIR}/process/posix/internal_linux.h
      ${CRBASE_SOURCE_DIR}/process/posix/launch_posix.cc
      ${CRBASE_SOURCE_DIR}/process/posix/process_handle_linux.cc
      ${CRBASE_SOURCE_DIR}/process/posix/process_iterator_linux.cc
      ${CRBASE_SOURCE_DIR}/process/posix/process_linux.cc
	)
  endif()

  source_group("process\\posix" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# random
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/random/guid.cc
  ${CRBASE_SOURCE_DIR}/random/guid.h
  ${CRBASE_SOURCE_DIR}/random/rand_util.cc
  ${CRBASE_SOURCE_DIR}/random/rand_util.h
  ${CRBASE_SOURCE_DIR}/random/token.cc
  ${CRBASE_SOURCE_DIR}/random/token.h
  ${CRBASE_SOURCE_DIR}/random/unguessable_token.cc
  ${CRBASE_SOURCE_DIR}/random/unguessable_token.h
)
source_group("random" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# strings
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/strings/char_traits.h
  ${CRBASE_SOURCE_DIR}/strings/format_macros.h
  ${CRBASE_SOURCE_DIR}/strings/strcat.cc
  ${CRBASE_SOURCE_DIR}/strings/strcat.h
  ${CRBASE_SOURCE_DIR}/strings/string_number_conversions.cc
  ${CRBASE_SOURCE_DIR}/strings/string_number_conversions.h
  ${CRBASE_SOURCE_DIR}/strings/string_piece.cc
  ${CRBASE_SOURCE_DIR}/strings/string_piece.h
  ${CRBASE_SOURCE_DIR}/strings/string_split.cc
  ${CRBASE_SOURCE_DIR}/strings/string_split.h
  ${CRBASE_SOURCE_DIR}/strings/string_tokenizer.h
  ${CRBASE_SOURCE_DIR}/strings/string_util.cc
  ${CRBASE_SOURCE_DIR}/strings/string_util.h
  ${CRBASE_SOURCE_DIR}/strings/string_util_constants.cc
  ${CRBASE_SOURCE_DIR}/strings/stringprintf.cc
  ${CRBASE_SOURCE_DIR}/strings/stringprintf.h
  ${CRBASE_SOURCE_DIR}/strings/utf_string_conversion_utils.cc
  ${CRBASE_SOURCE_DIR}/strings/utf_string_conversion_utils.h
  ${CRBASE_SOURCE_DIR}/strings/utf_string_conversions.cc
  ${CRBASE_SOURCE_DIR}/strings/utf_string_conversions.h
)
source_group("strings" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# strings\\internal
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/strings/internal/strcat_internal.h
  ${CRBASE_SOURCE_DIR}/strings/internal/string_number_conversions_internal.h
  ${CRBASE_SOURCE_DIR}/strings/internal/string_split_internal.h
  ${CRBASE_SOURCE_DIR}/strings/internal/string_util_internal.h
)
source_group("strings\\internal" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

#strings\\win
if(MINI_CHROMIUM_OS_WIN)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/strings/win/sys_string_conversions_win.cc
  )
  source_group("strings\\win" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

#strings\\posix
if(MINI_CHROMIUM_OS_POSIX)
  if(MINI_CHROMIUM_OS_APPLE)
    set(CRBASE_GROUP_SOURCES
      ${CRBASE_SOURCE_DIR}/strings/posix/sys_string_conversions_apple.mm
    )
  else()
    set(CRBASE_GROUP_SOURCES
      ${CRBASE_SOURCE_DIR}/strings/posix/sys_string_conversions_posix.cc
  )
  endif()
  source_group("strings\\posix" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# synchronization
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/synchronization/atomic_flag.cc
  ${CRBASE_SOURCE_DIR}/synchronization/atomic_flag.h
  ${CRBASE_SOURCE_DIR}/synchronization/condition_variable.h
  ${CRBASE_SOURCE_DIR}/synchronization/lock.cc
  ${CRBASE_SOURCE_DIR}/synchronization/lock.h
  ${CRBASE_SOURCE_DIR}/synchronization/lock_impl.h
  ${CRBASE_SOURCE_DIR}/synchronization/waitable_event.h
)
source_group("synchronization" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# synchronization\\win
if (MINI_CHROMIUM_OS_WIN)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/synchronization/win/condition_variable_win.cc
    ${CRBASE_SOURCE_DIR}/synchronization/win/lock_impl_win.cc
    ${CRBASE_SOURCE_DIR}/synchronization/win/waitable_event_win.cc
  )
  source_group("synchronization\\win" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# synchronization\\posix
if (MINI_CHROMIUM_OS_POSIX)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/synchronization/posix/condition_variable_posix.cc
    ${CRBASE_SOURCE_DIR}/synchronization/posix/lock_posix.cc
  )
  if (MINI_CHROMIUM_OS_APPLE)
    set (CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
      ${CRBASE_SOURCE_DIR}/synchronization/posix/waitable_event_apple.cc
    )
  else()
    set (CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
        ${CRBASE_SOURCE_DIR}/synchronization/posix/waitable_event_posix.cc
    )
  endif()
  source_group("synchronization\\posix" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# system
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/system/cpu_info.cc
  ${CRBASE_SOURCE_DIR}/system/cpu_info.h
)
source_group("system" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# threading
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/threading/platform_thread.cc
  ${CRBASE_SOURCE_DIR}/threading/platform_thread.h
  ${CRBASE_SOURCE_DIR}/threading/platform_thread_types.cc
  ${CRBASE_SOURCE_DIR}/threading/platform_thread_types.h
  ${CRBASE_SOURCE_DIR}/threading/scoped_blocking_call.cc
  ${CRBASE_SOURCE_DIR}/threading/scoped_blocking_call.h
  ${CRBASE_SOURCE_DIR}/threading/sequence_checker.h
  ${CRBASE_SOURCE_DIR}/threading/sequence_checker_impl.cc
  ${CRBASE_SOURCE_DIR}/threading/sequence_checker_impl.h
  ${CRBASE_SOURCE_DIR}/threading/sequence_token.cc
  ${CRBASE_SOURCE_DIR}/threading/sequence_token.h
  ${CRBASE_SOURCE_DIR}/threading/thread_checker.h
  ${CRBASE_SOURCE_DIR}/threading/thread_checker_impl.cc
  ${CRBASE_SOURCE_DIR}/threading/thread_checker_impl.h
  ${CRBASE_SOURCE_DIR}/threading/thread_collision_warner.cc
  ${CRBASE_SOURCE_DIR}/threading/thread_collision_warner.h
  ${CRBASE_SOURCE_DIR}/threading/thread_id_name_manager.cc
  ${CRBASE_SOURCE_DIR}/threading/thread_id_name_manager.h
  ${CRBASE_SOURCE_DIR}/threading/thread_local.h
  ${CRBASE_SOURCE_DIR}/threading/thread_local_internal.h
  ${CRBASE_SOURCE_DIR}/threading/thread_local_storage.cc
  ${CRBASE_SOURCE_DIR}/threading/thread_local_storage.h
  ${CRBASE_SOURCE_DIR}/threading/thread_restrictions.cc
  ${CRBASE_SOURCE_DIR}/threading/thread_restrictions.h
)
source_group("threading" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# threading\\internal
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/threading/internal/task_runner_handle_tls.cc
  ${CRBASE_SOURCE_DIR}/threading/internal/task_runner_handle_tls.h
)
source_group("threading\\internal" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# threading\\win
if (MINI_CHROMIUM_OS_WIN)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/threading/win/platform_thread_win.cc
    ${CRBASE_SOURCE_DIR}/threading/win/thread_local_storage_win.cc
    ${CRBASE_SOURCE_DIR}/threading/win/thread_tick_win.cc
  )
  source_group("threading\\win" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# threading\\posix
if(MINI_CHROMIUM_OS_POSIX)
  # all POSIX systems are supported.
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/threading/posix/thread_local_storage_posix.cc
    ${CRBASE_SOURCE_DIR}/threading/posix/platform_thread_posix.cc
  )

  # all non-apple POSIX systems are supported.
  if(NOT MINI_CHROMIUM_OS_APPLE)
    set(CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
      ${CRBASE_SOURCE_DIR}/threading/posix/thread_tick_posix.cc
    )
  endif()

  if (MINI_CHROMIUM_OS_APPLE)
    set(CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
      ${CRBASE_SOURCE_DIR}/threading/posix/platform_thread_apple.mm
      ${CRBASE_SOURCE_DIR}/threading/posix/thread_tick_apple.mm
	)
  elseif(MINI_CHROMIUM_OS_LINUX)
    set(CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
      ${CRBASE_SOURCE_DIR}/threading/posix/platform_thread_linux.cc
      ${CRBASE_SOURCE_DIR}/threading/posix/platform_thread_internal_linux.cc
      ${CRBASE_SOURCE_DIR}/threading/posix/platform_thread_internal_linux.h
	)
  endif()

  source_group("threading\\posix" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# time
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/time/elapsed_timer.cc
  ${CRBASE_SOURCE_DIR}/time/elapsed_timer.h
  ${CRBASE_SOURCE_DIR}/time/time.cc
  ${CRBASE_SOURCE_DIR}/time/time.h
)
source_group("time" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# time\\win
if (MINI_CHROMIUM_OS_WIN)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/time/win/time_win.cc
  )
  source_group("time\\win" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
# time\\posix
elseif (MINI_CHROMIUM_OS_POSIX)
  set(CRBASE_GROUP_SOURCES
    ${CRBASE_SOURCE_DIR}/time/posix/time_exploded_posix.cc
    ${CRBASE_SOURCE_DIR}/time/posix/time_conversion_posix.cc
  )
  if (MINI_CHROMIUM_OS_APPLE)
  set(CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
    ${CRBASE_SOURCE_DIR}/time/posix/time_apple.mm
  )
  else()
    set(CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
      ${CRBASE_SOURCE_DIR}/time/posix/time_posix.cc
  )
  endif()
  source_group("time\\posix" FILES ${CRBASE_GROUP_SOURCES})
  list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})
endif()

# util
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/util/scoped_clear_last_error.h
)
if(MINI_CHROMIUM_OS_WIN)
  set(CRBASE_GROUP_SOURCES ${CRBASE_GROUP_SOURCES}
    ${CRBASE_SOURCE_DIR}/util/scoped_clear_last_error_win.cc
  )
endif()
source_group("util" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# ---- THIRD PARTY -----

# third_party\\cityhash
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/third_party/cityhash/city.cc
  ${CRBASE_SOURCE_DIR}/third_party/cityhash/city.h
)
source_group("third_party\\cityhash" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# third_party\\double_conversion
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/bignum.cc
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/bignum.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/bignum-dtoa.cc
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/bignum-dtoa.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/cached-powers.cc
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/cached-powers.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/diy-fp.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/double-conversion.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/double-to-string.cc
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/double-to-string.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/fast-dtoa.cc
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/fast-dtoa.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/fixed-dtoa.cc
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/fixed-dtoa.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/ieee.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/string-to-double.cc
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/string-to-double.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/strtod.cc
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/strtod.h
  ${CRBASE_SOURCE_DIR}/third_party/double_conversion/double-conversion/utils.h
)
source_group("third_party\\double_conversion" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# third_party\\icu
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/third_party/icu/icu_utf.h
)
source_group("third_party\\icu" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# third_party\\nspr
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/third_party/nspr/prtime.cc
  ${CRBASE_SOURCE_DIR}/third_party/nspr/prtime.h
)
source_group("third_party\\nspr" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

# third_party\\superfasthash
set(CRBASE_GROUP_SOURCES
  ${CRBASE_SOURCE_DIR}/third_party/superfasthash/superfasthash.cc
)
source_group("third_party\\superfasthash" FILES ${CRBASE_GROUP_SOURCES})
list(APPEND CRBASE_SOURCES ${CRBASE_GROUP_SOURCES})

include_directories(${MINI_CHROMIUM_SOURCE_DIR})

if (MINI_CHROMIUM_COMPONENT_BUILD)
  add_library(crbase SHARED ${CRBASE_SOURCES})
  target_compile_definitions(crbase PRIVATE 
    MINI_CHROMIUM_COMPONENT_BUILD
    CRBASE_IMPLEMENTATION)
else()
  add_library(crbase STATIC ${CRBASE_SOURCES})
endif()

# win - dependencies
if (MINI_CHROMIUM_OS_WIN)
  set(CRBASE_LINK_LIBRARIES ${CRBASE_LINK_LIBRARIES}
    "winmm" "version" "userenv" "shlwapi"
  )
# apple - dependencies
elseif (MINI_CHROMIUM_OS_APPLE)
  find_library(FRAMEWORK_FOUNDATION Foundation REQUIRED)
  find_library(FRAMEWORK_CORE_FOUNDATION CoreFoundation REQUIRED)
  find_library(FRAMEWORK_APPKIT AppKit REQUIRED)
  find_library(FRAMEWORK_IOKIT IOKit REQUIRED)
  find_library(FRAMEWORK_SECURITY SECURITY REQUIRED)
  set(CRBASE_LINK_LIBRARIES ${CRBASE_LINK_LIBRARIES}
    ${FRAMEWORK_FOUNDATION}
    ${FRAMEWORK_CORE_FOUNDATION}
  	${FRAMEWORK_APPKIT}
  	${FRAMEWORK_IOKIT}
  	${FRAMEWORK_SECURITY}
# apple::MachPortRendezvousServer::HandleRequest
    "bsm"
  )
endif()
target_link_libraries(crbase PUBLIC ${CRBASE_LINK_LIBRARIES})