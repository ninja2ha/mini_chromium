// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRBASE_THREADING_PLATFORM_THREAD_REF_H_
#define MINI_CHROMIUM_SRC_CRBASE_THREADING_PLATFORM_THREAD_REF_H_

#include "cr_base/base_export.h"

#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_OS_WIN)
#include "cr_base/platform/win/windows_types.h"
#elif defined(MINI_CHROMIUM_OS_POSIX)
#include <pthread.h>
#include <unistd.h>
#endif  // defined(MINI_CHROMIUM_OS_POSIX)

namespace cr {

// Used for logging. Always an integer value.
#if defined(MINI_CHROMIUM_OS_WIN)
typedef DWORD PlatformThreadId;
#elif defined(MINI_CHROMIUM_OS_APPLE)
typedef mach_port_t PlatformThreadId;
#elif defined(MINI_CHROMIUM_OS_POSIX)
typedef pid_t PlatformThreadId;
#endif  // defined(MINI_CHROMIUM_OS_WIN)

constexpr PlatformThreadId kInvalidThreadId = 0;


// -- PlatformThreadHandle -----------------------------------------------------

// Used to operate on threads.
class PlatformThreadHandle {
 public:
#if defined(MINI_CHROMIUM_OS_WIN)
  typedef void* Handle;
#elif defined(MINI_CHROMIUM_OS_POSIX)
  typedef pthread_t Handle;
#endif

  constexpr PlatformThreadHandle() : handle_(0) {}

  explicit constexpr PlatformThreadHandle(Handle handle) : handle_(handle) {}

  bool is_equal(const PlatformThreadHandle& other) const {
    return handle_ == other.handle_;
  }

  bool is_null() const {
    return !handle_;
  }

  Handle platform_handle() const {
    return handle_;
  }

 private:
  Handle handle_;
};

// Used for thread checking and debugging.
// Meant to be as fast as possible.
// These are produced by PlatformThreadRef::Current(), and used to later
// check if we are on the same thread or not by using ==. These are safe
// to copy between threads, but can't be copied to another process as they
// have no meaning there. Also, the internal identifier can be re-used
// after a thread dies, so a PlatformThreadRef cannot be reliably used
// to distinguish a new thread from an old, dead thread.
class CRBASE_EXPORT PlatformThreadRef {
 public:
#if defined(MINI_CHROMIUM_OS_WIN)
  typedef DWORD RefType;
#elif defined(MINI_CHROMIUM_OS_POSIX)
  typedef pthread_t RefType;
#else
#error Unsupport platform
#endif

  constexpr PlatformThreadRef() : id_(0) {}

  explicit constexpr PlatformThreadRef(RefType id) : id_(id) {}

  bool operator==(PlatformThreadRef other) const {
    return id_ == other.id_;
  }

  bool operator!=(PlatformThreadRef other) const { return id_ != other.id_; }

  bool is_null() const {
    return id_ == 0;
  }

 private:
  RefType id_;
};

namespace PlatformThread {

// Gets the current thread id, which may be useful for logging purposes.
CRBASE_EXPORT PlatformThreadId CurrentId();

// Get the handle representing the current thread. On Windows, this is a
// pseudo handle constant which will always represent the thread using it and
// hence should not be shared with other threads nor be used to differentiate
// the current thread from another.
CRBASE_EXPORT PlatformThreadHandle CurrentHandle();

// Gets the current thread reference, which can be used to check if
// we're on the right thread quickly.
CRBASE_EXPORT PlatformThreadRef CurrentRef();

#if defined(MINI_CHROMIUM_OS_LINUX)
namespace internal {
// Current thread id is cached in thread local storage for performance reasons.
// In some rare cases it's important to clear that cache explicitly (e.g. after
// going through clone() syscall which does not call pthread_atfork()
// handlers).
CRBASE_EXPORT void ClearTidCache();
}  // namespace internal
#endif

}  // namespace PlatformThread

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_THREADING_PLATFORM_THREAD_REF_H_
