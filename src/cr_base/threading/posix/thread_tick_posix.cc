// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_base/threading/thread_tick.h"

#include <stdint.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "cr_base/logging/logging.h"
#include "cr_base/numerics/safe_math.h"
#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_OS_ANDROID) && !defined(__LP64__)
#include <time64.h>
#endif

// Ensure the Fuchsia and Mac builds do not include this module. Instead,
// non-POSIX implementation is used for sampling the system clocks.
#if defined(MINI_CHROMIUM_OS_APPLE)
#error "This implementation is for POSIX platforms other than Mac."
#endif

namespace {

int64_t ConvertTimespecToMicros(const struct timespec& ts) {
  // On 32-bit systems, the calculation cannot overflow int64_t.
  // 2**32 * 1000000 + 2**64 / 1000 < 2**63
  if (sizeof(ts.tv_sec) <= 4 && sizeof(ts.tv_nsec) <= 8) {
    int64_t result = ts.tv_sec;
    result *= cr::Time::kMicrosecondsPerSecond;
    result += (ts.tv_nsec / cr::Time::kNanosecondsPerMicrosecond);
    return result;
  }
  cr::CheckedNumeric<int64_t> result(ts.tv_sec);
  result *= cr::Time::kMicrosecondsPerSecond;
  result += (ts.tv_nsec / cr::Time::kNanosecondsPerMicrosecond);
  return result.ValueOrDie();
}

// Helper function to get results from clock_gettime() and convert to a
// microsecond timebase. Minimum requirement is MONOTONIC_CLOCK to be supported
// on the system. FreeBSD 6 has CLOCK_MONOTONIC but defines
// _POSIX_MONOTONIC_CLOCK to -1.
#if (defined(MINI_CHROMIUM_OS_POSIX) && defined(_POSIX_MONOTONIC_CLOCK) && \
     _POSIX_MONOTONIC_CLOCK >= 0) ||                                       \
    defined(MINI_CHROMIUM_OS_BSD) || defined(MINI_CHROMIUM_OS_ANDROID)
int64_t ClockNow(clockid_t clk_id) {
  struct timespec ts;
  CR_CHECK(clock_gettime(clk_id, &ts) == 0);
  return ConvertTimespecToMicros(ts);
}

cr::Optional<int64_t> MaybeClockNow(clockid_t clk_id) {
  struct timespec ts;
  int res = clock_gettime(clk_id, &ts);
  if (res == 0)
    return ConvertTimespecToMicros(ts);
  return cr::nullopt;
}

#else  // _POSIX_MONOTONIC_CLOCK
#error No usable tick clock function on this platform.
#endif  // _POSIX_MONOTONIC_CLOCK

}  // namespace

namespace cr {

ThreadTicks ThreadTicks::Now() {
#if (defined(_POSIX_THREAD_CPUTIME) && (_POSIX_THREAD_CPUTIME >= 0)) || \
    defined(MINI_CHROMIUM_OS_ANDROID)
  return ThreadTicks() +
         TimeDelta::FromMicroseconds(ClockNow(CLOCK_THREAD_CPUTIME_ID));
#else
  CR_NOTREACHED();
  return ThreadTicks();
#endif
}

}  // namespace cr
