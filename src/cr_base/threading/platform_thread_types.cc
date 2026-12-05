// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_base/threading/platform_thread_types.h"

#include <stddef.h>

#include "cr_base/memory/no_destructor.h"
#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_OS_WIN)
typedef struct IUnknown IUnknown; // fix bugs in vs2017_xp
#include <windows.h>
#elif defined(MINI_CHROMIUM_OS_POSIX)
#include <pthread.h>
#endif  // defined(MINI_CHROMIUM_OS_WIN)

namespace cr {
namespace PlatformThread {

#if defined(MINI_CHROMIUM_OS_LINUX)
namespace {

// Store the thread ids in local storage since calling the SWI can be
// expensive and PlatformThread::CurrentId is used liberally. Clear
// the stored value after a fork() because forking changes the thread
// id. Forking without going through fork() (e.g. clone()) is not
// supported, but there is no known usage. Using thread_local is
// fine here (despite being banned) since it is going to be allowed
// but is blocked on a clang bug for Mac (https://crbug.com/829078)
// and we can't use ThreadLocalStorage because of re-entrancy due to
// CR_CHECK/CR_DCHECKs.
thread_local pid_t g_thread_id = -1;

class InitAtFork {
 public:
  InitAtFork() { pthread_atfork(nullptr, nullptr, internal::ClearTidCache); }
 private:
};

}  // namesapce

namespace internal {

void ClearTidCache() {
  g_thread_id = -1;
}

}  // namespace internal

#endif  // defined(MINI_CHROMIUM_OS_LINUX)

PlatformThreadId CurrentId() {
  // Pthreads doesn't have the concept of a thread ID, so we have to reach down
  // into the kernel.
#if defined(MINI_CHROMIUM_OS_WIN)
  return ::GetCurrentThreadId();
#elif defined(MINI_CHROMIUM_OS_APPLE)
  return pthread_mach_thread_np(pthread_self());
#elif defined(MINI_CHROMIUM_OS_LINUX)
  static NoDestructor<InitAtFork> init_at_fork;
    if (g_thread_id == -1) {
      g_thread_id = syscall(__NR_gettid);
    } else {
      CR_DCHECK(g_thread_id == syscall(__NR_gettid))
          << "Thread id stored in TLS is different from thread id returned by "
             "the system. It is likely that the process was forked without going "
             "through fork().";
    }
    return g_thread_id;
#elif defined(MINI_CHROMIUM_OS_POSIX)
  return reinterpret_cast<intptr_t>(pthread_self());
#else
#error  Unsupport platform
#endif // defined(MINI_CHROMIUM_OS_WIN)
}

PlatformThreadHandle CurrentHandle() {
#if defined(MINI_CHROMIUM_OS_WIN)
  return PlatformThreadHandle(::GetCurrentThread());
#elif defined(MINI_CHROMIUM_OS_POSIX)
  return PlatformThreadHandle(::pthread_self());
#else
#error Unsupported platform
#endif  // defined(MINI_CHROMIUM_OS_WIN)
}

PlatformThreadRef CurrentRef() {
#if defined(MINI_CHROMIUM_OS_WIN)
  return PlatformThreadRef(::GetCurrentThreadId());
#elif defined(MINI_CHROMIUM_OS_POSIX)
  return PlatformThreadRef(::pthread_self());
#else
#error Unsupported platform
#endif  // defined(MINI_CHROMIUM_OS_WIN)
}

}  // namespace PlatformThread
}  // namespace cr
