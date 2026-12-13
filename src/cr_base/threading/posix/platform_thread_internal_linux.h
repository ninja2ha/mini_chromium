// Copyright 2015 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRBASE_THREADING_POSIX_PLATFORM_THREAD_INTERNAL_POSIX_H_
#define MINI_CHROMIUM_SRC_CRBASE_THREADING_POSIX_PLATFORM_THREAD_INTERNAL_POSIX_H_

#include "cr_base/base_export.h"
#include "cr_base/containers/optional.h"
#include "cr_base/threading/platform_thread.h"

namespace cr {

namespace internal {

struct ThreadPriorityToNiceValuePair {
  ThreadPriority priority;
  int nice_value;
};
// The elements must be listed in the order of increasing priority (lowest
// priority first), that is, in the order of decreasing nice values (highest
// nice value first).
CRBASE_EXPORT extern
const ThreadPriorityToNiceValuePair kThreadPriorityToNiceValueMap[4];

// Returns the nice value matching |priority| based on the platform-specific
// implementation of kThreadPriorityToNiceValueMap.
CRBASE_EXPORT int ThreadPriorityToNiceValue(ThreadPriority priority);

// Returns the ThreadPrioirty matching |nice_value| based on the platform-
// specific implementation of kThreadPriorityToNiceValueMap.
CRBASE_EXPORT ThreadPriority NiceValueToThreadPriority(int nice_value);

// If non-nullopt, this return value will be used as the platform-specific
// result of CanIncreaseThreadPriority().
CRBASE_EXPORT Optional<bool> CanIncreaseCurrentThreadPriorityForPlatform(
    ThreadPriority priority);

// Allows platform specific tweaks to the generic POSIX solution for
// SetCurrentThreadPriority(). Returns true if the platform-specific
// implementation handled this |priority| change, false if the generic
// implementation should instead proceed.
CRBASE_EXPORT bool SetCurrentThreadPriorityForPlatform(ThreadPriority priority);

// If non-null, this return value will be used as the platform-specific result
// of CanIncreaseThreadPriority().
CRBASE_EXPORT Optional<ThreadPriority> GetCurrentThreadPriorityForPlatform();

}  // namespace internal

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_THREADING_POSIX_PLATFORM_THREAD_INTERNAL_POSIX_H_