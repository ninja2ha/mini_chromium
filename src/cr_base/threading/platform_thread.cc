// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_base/threading/platform_thread.h"

#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_OS_WIN)
typedef struct IUnknown IUnknown; // fix bugs in vs2017_xp
#include <windows.h>
#elif defined(MINI_CHROMIUM_OS_POSIX)
#include <stddef.h>
#include <stdint.h>
#include <sys/time.h>

#include <pthread.h>
#include <sched.h>
#endif  // defined(MINI_CHROMIUM_OS_WIN)

namespace cr {
namespace PlatformThread {

// Yield the current thread so another thread can be scheduled.
void YieldCurrentThread() {
#if defined(MINI_CHROMIUM_OS_WIN)
  ::Sleep(0);
#elif defined(MINI_CHROMIUM_OS_POSIX)
  sched_yield();
#endif
}

// Sleeps for the specified duration (real-time; ignores time overrides).
// Note: The sleep duration may be in cr::Time or cr::TimeTicks, depending
// on platform. 
void Sleep(cr::TimeDelta duration) {
#if defined(MINI_CHROMIUM_OS_WIN)
  // When measured with a high resolution clock, Sleep() sometimes returns much
  // too early. We may need to call it repeatedly to get the desired duration.
  // PlatformThread::Sleep doesn't support mock-time, so this always uses
  // real-time.
  const TimeTicks end = TimeTicks::Now() + duration;
  for (TimeTicks now = TimeTicks::Now(); now < end; now = TimeTicks::Now()) {
    ::Sleep(static_cast<DWORD>((end - now).InMillisecondsRoundedUp()));
  }
#elif defined(MINI_CHROMIUM_OS_POSIX)
  struct timespec sleep_time, remaining;

  // Break the duration into seconds and nanoseconds.
  // NOTE: TimeDelta's microseconds are int64s while timespec's
  // nanoseconds are longs, so this unpacking must prevent overflow.
  sleep_time.tv_sec = duration.InSeconds();
  duration -= TimeDelta::FromSeconds(sleep_time.tv_sec);
  sleep_time.tv_nsec = duration.InMicroseconds() * 1000;  // nanoseconds

  while (nanosleep(&sleep_time, &remaining) == -1 && errno == EINTR)
    sleep_time = remaining;
#endif  // defined(MINI_CHORMIUM_OS_WIN)
}


TimeDelta GetRealtimePeriod(Delegate* delegate) {
  if (delegate)
    return delegate->GetRealtimePeriod();
  return TimeDelta();
}

TimeDelta Delegate::GetRealtimePeriod() {
  return TimeDelta();
}

}  // namespace PlatformThread
}  // namespace cr
