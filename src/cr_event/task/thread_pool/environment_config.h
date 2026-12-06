// Copyright 2017 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_ENVIRONMENT_CONFIG_H_
#define MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_ENVIRONMENT_CONFIG_H_

#include <stddef.h>

#include "cr_event/event_export.h"
#include "cr_event/task/task_traits.h"
#include "cr_event/threading/thread.h"

namespace cr {
namespace internal {

// TODO(etiennep): This is now specific to
// PooledSingleThreadTaskRunnerManager, move it there.
enum EnvironmentType {
  FOREGROUND = 0,
  FOREGROUND_BLOCKING,
  BACKGROUND,
  BACKGROUND_BLOCKING,
  ENVIRONMENT_COUNT  // Always last.
};

// Order must match the EnvironmentType enum.
struct EnvironmentParams {
  // The threads and histograms of this environment will be labeled with
  // the thread pool name concatenated to this.
  const char* name_suffix;

  // Preferred priority for threads in this environment; the actual thread
  // priority depends on shutdown state and platform capabilities.
  ThreadPriority priority_hint;
};

constexpr EnvironmentParams kEnvironmentParams[] = {
    {"Foreground", cr::ThreadPriority::NORMAL},
    {"ForegroundBlocking", cr::ThreadPriority::NORMAL},
    {"Background", cr::ThreadPriority::BACKGROUND},
    {"BackgroundBlocking", cr::ThreadPriority::BACKGROUND},
};

// Returns true if this platform supports having WorkerThreads running with a
// background priority.
CREVENT_EXPORT bool CanUseBackgroundPriorityForWorkerThread();

}  // namespace internal
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_ENVIRONMENT_CONFIG_H_
