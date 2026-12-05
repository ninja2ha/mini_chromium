// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_base/threading/thread_tick.h"

#import <Foundation/Foundation.h>
#include <mach/mach.h>
#include <mach/mach_time.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/sysctl.h>
#include <sys/time.h>
#include <sys/types.h>
#include <time.h>

#include "cr_base/logging/apple/logging_apple.h"
#include "cr_base/numerics/safe_conversions.h"
#include "cr_base/compiler_platform.h"

namespace cr {

namespace {

int64_t ComputeThreadTicks() {
#if defined(MINI_CHROMIUM_OS_IOS)
  CR_NOTREACHED();
  return 0;
#else
  // The pthreads library keeps a cached reference to the thread port, which
  // does not have to be released like mach_thread_self() does.
  mach_port_t thread_port = pthread_mach_thread_np(pthread_self());
  if (thread_port == MACH_PORT_NULL) {
    CR_DLOG(Error) << "Failed to get pthread_mach_thread_np()";
    return 0;
  }

  mach_msg_type_number_t thread_info_count = THREAD_BASIC_INFO_COUNT;
  thread_basic_info_data_t thread_info_data;

  kern_return_t kr = thread_info(
      thread_port, THREAD_BASIC_INFO,
      reinterpret_cast<thread_info_t>(&thread_info_data), &thread_info_count);
  CR_MACH_DCHECK(kr == KERN_SUCCESS, kr) << "thread_info";

  cr::CheckedNumeric<int64_t> absolute_micros(
      thread_info_data.user_time.seconds +
      thread_info_data.system_time.seconds);
  absolute_micros *= cr::Time::kMicrosecondsPerSecond;
  absolute_micros += (thread_info_data.user_time.microseconds +
                      thread_info_data.system_time.microseconds);
  return absolute_micros.ValueOrDie();
#endif  // defined(MINI_CHROMIUM_OS_IOS)
}

}  // namespace

ThreadTicks ThreadTicks::Now() {
  return ThreadTicks() + TimeDelta::FromMicroseconds(ComputeThreadTicks());
}

}  // namespace cr