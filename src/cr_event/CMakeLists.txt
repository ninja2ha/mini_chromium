if (NOT MINI_CHROMIUM_OS OR NOT MINI_CHROMIUM_SOURCE_DIR)
    message(STATUS "MINI_CHROMIUM_OS:${MINI_CHROMIUM_OS}")
    message(STATUS "MINI_CHROMIUM_SOURCE_DIR:${MINI_CHROMIUM_SOURCE_DIR}")
    message(FATAL_ERROR "Please add support for your platform in the root CMakeLists.txt")
endif()

set(CREVENT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})
set(CREVENT_SOURCES 
  ${CREVENT_SOURCE_DIR}/current_thread.cc
  ${CREVENT_SOURCE_DIR}/current_thread.h
  ${CREVENT_SOURCE_DIR}/event_export.h
  ${CREVENT_SOURCE_DIR}/observer_list.h
  ${CREVENT_SOURCE_DIR}/observer_list_threadsafe.cc
  ${CREVENT_SOURCE_DIR}/observer_list_threadsafe.h
  ${CREVENT_SOURCE_DIR}/post_task.cc
  ${CREVENT_SOURCE_DIR}/post_task.h
  ${CREVENT_SOURCE_DIR}/run_loop.cc
  ${CREVENT_SOURCE_DIR}/run_loop.h
  ${CREVENT_SOURCE_DIR}/sequenced_task_runner_handle.cc
  ${CREVENT_SOURCE_DIR}/sequenced_task_runner_handle.h
  ${CREVENT_SOURCE_DIR}/single_thread_task_executor.cc
  ${CREVENT_SOURCE_DIR}/single_thread_task_executor.h
  ${CREVENT_SOURCE_DIR}/thread_pool.cc
  ${CREVENT_SOURCE_DIR}/thread_pool.h
  ${CREVENT_SOURCE_DIR}/thread_task_runner_handle.cc
  ${CREVENT_SOURCE_DIR}/thread_task_runner_handle.h
)

# containers
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/containers/id_map.h
  ${CREVENT_SOURCE_DIR}/containers/intrusive_heap.cc
  ${CREVENT_SOURCE_DIR}/containers/intrusive_heap.h
  ${CREVENT_SOURCE_DIR}/containers/linked_list.cc
  ${CREVENT_SOURCE_DIR}/containers/linked_list.h
)
source_group("containers" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# buffer
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/buffer/io_buffer.cc
  ${CREVENT_SOURCE_DIR}/buffer/io_buffer.h
  ${CREVENT_SOURCE_DIR}/buffer/io_buffer_pool.cc
  ${CREVENT_SOURCE_DIR}/buffer/io_buffer_pool.h
)
source_group("buffer" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

#files\\posix
if (MINI_CHROMIUM_OS_POSIX)
  set(CREVENT_GROUP_SOURCES
    ${CREVENT_SOURCE_DIR}/files/posix/file_descriptor_watcher_posix.cc
    ${CREVENT_SOURCE_DIR}/files/posix/file_descriptor_watcher_posix.h
  )
  source_group("file\\posix" FILES ${CREVENT_GROUP_SOURCES})
  list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})
endif()

# internal
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/internal/observer_list_internal.cc
  ${CREVENT_SOURCE_DIR}/internal/observer_list_internal.h
  ${CREVENT_SOURCE_DIR}/internal/observer_list_types.cc
  ${CREVENT_SOURCE_DIR}/internal/observer_list_types.h
  ${CREVENT_SOURCE_DIR}/internal/parameter_pack.h
  ${CREVENT_SOURCE_DIR}/internal/traits_bag.h
)
source_group("internal" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# message_pump
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/message_pump/message_pump.cc
  ${CREVENT_SOURCE_DIR}/message_pump/message_pump.h
  ${CREVENT_SOURCE_DIR}/message_pump/message_pump_default.cc
  ${CREVENT_SOURCE_DIR}/message_pump/message_pump_default.h
  ${CREVENT_SOURCE_DIR}/message_pump/message_pump_for_io.h
  ${CREVENT_SOURCE_DIR}/message_pump/message_pump_for_ui.h
  ${CREVENT_SOURCE_DIR}/message_pump/message_pump_type.h
  ${CREVENT_SOURCE_DIR}/message_pump/timer_slack.h
  ${CREVENT_SOURCE_DIR}/message_pump/work_id_provider.cc
  ${CREVENT_SOURCE_DIR}/message_pump/work_id_provider.h
)
source_group("message_pump" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# message_pump\\win
if(MINI_CHROMIUM_OS_WIN)
  set(CREVENT_GROUP_SOURCES
    ${CREVENT_SOURCE_DIR}/message_pump/win/message_pump_win.cc
    ${CREVENT_SOURCE_DIR}/message_pump/win/message_pump_win.h
  )
  source_group("message_pump\\win" FILES ${CREVENT_GROUP_SOURCES})
  list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# message_pump\\posix
elseif(MINI_CHROMIUM_OS_POSIX)
  set(CREVENT_GROUP_SOURCES
    ${CREVENT_SOURCE_DIR}/message_pump/posix/watchable_io_message_pump_posix.cc
    ${CREVENT_SOURCE_DIR}/message_pump/posix/watchable_io_message_pump_posix.h
  )
  if(MINI_CHROMIUM_OS_APPLE)
    set(CREVENT_GROUP_SOURCES ${CREVENT_GROUP_SOURCES}
      ${CREVENT_SOURCE_DIR}/message_pump/posix/message_pump_apple.h
      ${CREVENT_SOURCE_DIR}/message_pump/posix/message_pump_apple.mm
      ${CREVENT_SOURCE_DIR}/message_pump/posix/message_pump_kqueue.cc
      ${CREVENT_SOURCE_DIR}/message_pump/posix/message_pump_kqueue.h
    )    
  endif()
  source_group("message_pump\\posix" FILES ${CREVENT_GROUP_SOURCES})
  list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})
endif()

# platform\\win
if(MINI_CHROMIUM_OS_WIN)
  set(CREVENT_GROUP_SOURCES
    ${CREVENT_SOURCE_DIR}/platform/win/message_window.cc
    ${CREVENT_SOURCE_DIR}/platform/win/message_window.h
    ${CREVENT_SOURCE_DIR}/platform/win/object_watcher.cc
    ${CREVENT_SOURCE_DIR}/platform/win/object_watcher.h
    ${CREVENT_SOURCE_DIR}/platform/win/windows_types.h
  )
  source_group("platform\\win" FILES ${CREVENT_GROUP_SOURCES})
  list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# platform\\apple
elseif(MINI_CHROMIUM_OS_APPLE)
  set(CREVENT_GROUP_SOURCES
    ${CREVENT_SOURCE_DIR}/platform/apple/call_with_eh_frame.cc
    ${CREVENT_SOURCE_DIR}/platform/apple/call_with_eh_frame.h
    ${CREVENT_SOURCE_DIR}/platform/apple/call_with_eh_frame_asm.S
    ${CREVENT_SOURCE_DIR}/platform/apple/scoped_ionotificationportref.h
    ${CREVENT_SOURCE_DIR}/platform/apple/scoped_mach_vm.cc
    ${CREVENT_SOURCE_DIR}/platform/apple/scoped_mach_vm.h
  )
  source_group("platform\\apple" FILES ${CREVENT_GROUP_SOURCES})
  list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})
endif()

# power_monitor
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/power_monitor/power_monitor.cc
  ${CREVENT_SOURCE_DIR}/power_monitor/power_monitor.h
  ${CREVENT_SOURCE_DIR}/power_monitor/power_monitor_device_source.cc
  ${CREVENT_SOURCE_DIR}/power_monitor/power_monitor_device_source.h
  ${CREVENT_SOURCE_DIR}/power_monitor/power_monitor_source.cc
  ${CREVENT_SOURCE_DIR}/power_monitor/power_monitor_source.h
  ${CREVENT_SOURCE_DIR}/power_monitor/power_observer.h
)
if(MINI_CHROMIUM_OS_WIN)
  set(CREVENT_GROUP_SOURCES ${CREVENT_GROUP_SOURCES}
    ${CREVENT_SOURCE_DIR}/power_monitor/power_monitor_device_source_win.cc
  )
elseif(MINI_CHROMIUM_OS_MAC)
  set(CREVENT_GROUP_SOURCES ${CREVENT_GROUP_SOURCES}
    ${CREVENT_SOURCE_DIR}/power_monitor/power_monitor_device_source_mac.mm
    ${CREVENT_SOURCE_DIR}/power_monitor/thermal_state_observer_mac.h
    ${CREVENT_SOURCE_DIR}/power_monitor/thermal_state_observer_mac.mm
  )
else()
  set(CREVENT_GROUP_SOURCES ${CREVENT_GROUP_SOURCES}
    ${CREVENT_SOURCE_DIR}/power_monitor/power_monitor_device_source_stub.cc
  )
endif()
source_group("power_monitor" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# task
set(CREVENT_GROUP_SOURCES
#  ${CREVENT_SOURCE_DIR}/task/current_thread.cc
#  ${CREVENT_SOURCE_DIR}/task/current_thread.h
  ${CREVENT_SOURCE_DIR}/task/pending_task.cc
  ${CREVENT_SOURCE_DIR}/task/pending_task.h
  ${CREVENT_SOURCE_DIR}/task/post_job.cc
  ${CREVENT_SOURCE_DIR}/task/post_job.h
  ${CREVENT_SOURCE_DIR}/task/scoped_set_task_priority_for_current_thread.cc
  ${CREVENT_SOURCE_DIR}/task/scoped_set_task_priority_for_current_thread.h
  ${CREVENT_SOURCE_DIR}/task/sequenced_task_runner.cc
  ${CREVENT_SOURCE_DIR}/task/sequenced_task_runner.h
#  ${CREVENT_SOURCE_DIR}/task/sequenced_task_runner_handle.cc
#  ${CREVENT_SOURCE_DIR}/task/sequenced_task_runner_handle.h
  ${CREVENT_SOURCE_DIR}/task/sequenced_task_runner_helpers.h
  ${CREVENT_SOURCE_DIR}/task/simple_task_executor.cc
  ${CREVENT_SOURCE_DIR}/task/simple_task_executor.h
#  ${CREVENT_SOURCE_DIR}/task/single_thread_task_executor.cc
#  ${CREVENT_SOURCE_DIR}/task/single_thread_task_executor.h
  ${CREVENT_SOURCE_DIR}/task/single_thread_task_runner_thread_mode.h
  ${CREVENT_SOURCE_DIR}/task/task_executor.cc
  ${CREVENT_SOURCE_DIR}/task/task_executor.h
  ${CREVENT_SOURCE_DIR}/task/task_features.h
  ${CREVENT_SOURCE_DIR}/task/task_observer.h
  ${CREVENT_SOURCE_DIR}/task/task_runner.cc
  ${CREVENT_SOURCE_DIR}/task/task_runner.h
  ${CREVENT_SOURCE_DIR}/task/task_traits.cc
  ${CREVENT_SOURCE_DIR}/task/task_traits.h
  ${CREVENT_SOURCE_DIR}/task/task_traits_extension.h
#  ${CREVENT_SOURCE_DIR}/task/thread_task_runner_handle.cc
#  ${CREVENT_SOURCE_DIR}/task/thread_task_runner_handle.h
  ${CREVENT_SOURCE_DIR}/task/updateable_sequenced_task_runner.h
)
source_group("task" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# task\\common
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/task/common/checked_lock.h
  ${CREVENT_SOURCE_DIR}/task/common/checked_lock_impl.cc
  ${CREVENT_SOURCE_DIR}/task/common/checked_lock_impl.h
  ${CREVENT_SOURCE_DIR}/task/common/intrusive_heap.h
  ${CREVENT_SOURCE_DIR}/task/common/operations_controller.cc
  ${CREVENT_SOURCE_DIR}/task/common/operations_controller.h
  ${CREVENT_SOURCE_DIR}/task/common/scoped_defer_task_posting.cc
  ${CREVENT_SOURCE_DIR}/task/common/scoped_defer_task_posting.h
)
source_group("task\\common" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# task\\internal
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/task/internal/post_task_and_reply_impl.cc
  ${CREVENT_SOURCE_DIR}/task/internal/post_task_and_reply_impl.h
  ${CREVENT_SOURCE_DIR}/task/internal/post_task_and_reply_with_result_internal.h
  ${CREVENT_SOURCE_DIR}/task/internal/sequence_local_storage_map.cc
  ${CREVENT_SOURCE_DIR}/task/internal/sequence_local_storage_map.h
  ${CREVENT_SOURCE_DIR}/task/internal/sequence_local_storage_slot.cc
  ${CREVENT_SOURCE_DIR}/task/internal/sequence_local_storage_slot.h
)
source_group("task\\internal" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# task\\sequence_manager
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/associated_thread_id.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/associated_thread_id.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/atomic_flag_set.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/atomic_flag_set.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/enqueue_order.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/enqueue_order_generator.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/enqueue_order_generator.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/lazily_deallocated_deque.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/lazy_now.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/lazy_now.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/real_time_domain.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/real_time_domain.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/sequence_manager.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/sequence_manager.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/sequence_manager_impl.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/sequence_manager_impl.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/sequenced_task_source.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/task_queue.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/task_queue.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/task_queue_impl.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/task_queue_impl.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/task_queue_selector.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/task_queue_selector.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/task_queue_selector_logic.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/task_time_observer.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/tasks.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/tasks.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/thread_controller.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/thread_controller.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/thread_controller_impl.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/thread_controller_impl.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/thread_controller_power_monitor.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/thread_controller_power_monitor.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/thread_controller_with_message_pump_impl.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/thread_controller_with_message_pump_impl.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/time_domain.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/time_domain.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/work_deduplicator.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/work_deduplicator.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/work_queue.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/work_queue.h
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/work_queue_sets.cc
  ${CREVENT_SOURCE_DIR}/task/sequence_manager/work_queue_sets.h
)
source_group("task\\sequence_manager" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# task\\thread_pool
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/task/thread_pool/delayed_task_manager.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/delayed_task_manager.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/environment_config.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/environment_config.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/job_task_source.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/job_task_source.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/pooled_parallel_task_runner.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/pooled_parallel_task_runner.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/pooled_sequenced_task_runner.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/pooled_sequenced_task_runner.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/pooled_single_thread_task_runner_manager.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/pooled_single_thread_task_runner_manager.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/pooled_task_runner_delegate.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/pooled_task_runner_delegate.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/priority_queue.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/priority_queue.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/sequence.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/sequence.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/service_thread.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/service_thread.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/task.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/task.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/task_source.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/task_source.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/task_source_sort_key.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/task_source_sort_key.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/task_tracker.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/task_tracker.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/thread_group.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/thread_group.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/thread_group_impl.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/thread_group_impl.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/thread_pool_impl.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/thread_pool_impl.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/thread_pool_instance.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/thread_pool_instance.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/worker_thread.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/worker_thread.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/worker_thread_observer.h
  ${CREVENT_SOURCE_DIR}/task/thread_pool/worker_thread_stack.cc
  ${CREVENT_SOURCE_DIR}/task/thread_pool/worker_thread_stack.h
)
if(MINI_CHROMIUM_OS_POSIX)
  set(CREVENT_GROUP_SOURCES ${CREVENT_GROUP_SOURCES} 
    ${CREVENT_SOURCE_DIR}/task/thread_pool/task_tracker_posix.cc
    ${CREVENT_SOURCE_DIR}/task/thread_pool/task_tracker_posix.h
  )
endif()
source_group("task\\thread_pool" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# threading
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/threading/simple_thread.cc
  ${CREVENT_SOURCE_DIR}/threading/simple_thread.h
  ${CREVENT_SOURCE_DIR}/threading/thread.cc
  ${CREVENT_SOURCE_DIR}/threading/thread.h
)
source_group("threading" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# time
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/time/clock.cc
  ${CREVENT_SOURCE_DIR}/time/clock.h
  ${CREVENT_SOURCE_DIR}/time/tick_clock.cc
  ${CREVENT_SOURCE_DIR}/time/tick_clock.h
)
source_group("time" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

# timer
set(CREVENT_GROUP_SOURCES
  ${CREVENT_SOURCE_DIR}/timer/timer.cc
  ${CREVENT_SOURCE_DIR}/timer/timer.h
)
source_group("timer" FILES ${CREVENT_GROUP_SOURCES})
list(APPEND CREVENT_SOURCES ${CREVENT_GROUP_SOURCES})

include_directories(${MINI_CHROMIUM_SOURCE_DIR})
if (MINI_CHROMIUM_COMPONENT_BUILD)
  add_library(crevent SHARED ${CREVENT_SOURCES})
  target_compile_definitions(crevent PRIVATE 
    MINI_CHROMIUM_COMPONENT_BUILD
    CREVENT_IMPLEMENTATION)
else()
  add_library(crevent STATIC ${CREVENT_SOURCES})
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
target_link_libraries(crevent PUBLIC crbase)