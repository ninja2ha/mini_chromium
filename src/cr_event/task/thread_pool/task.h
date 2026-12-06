// Copyright 2016 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_TASK_H_
#define MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_TASK_H_

#include "cr_base/functional/callback.h"
#include "cr_base/location.h"
#include "cr_base/memory/ref_counted.h"
#include "cr_base/time/time.h"

#include "cr_event/event_export.h"
#include "cr_event/task/pending_task.h"
#include "cr_event/task/sequenced_task_runner.h"

namespace cr {
namespace internal {

// A task is a unit of work inside the thread pool. Support for tracing and
// profiling inherited from PendingTask.
// TODO(etiennep): This class is now equivalent to PendingTask, remove it.
struct CREVENT_EXPORT Task : public PendingTask {
  Task() = default;

  // |posted_from| is the site the task was posted from. |task| is the closure
  // to run. |delay| is a delay that must expire before the Task runs.
  Task(const Location& posted_from, OnceClosure task, TimeDelta delay);

  // Task is move-only to avoid mistakes that cause reference counts to be
  // accidentally bumped.
  Task(Task&& other) noexcept;

  Task(const Task&) = delete;
  Task& operator=(const Task&) = delete;

  ~Task() = default;

  Task& operator=(Task&& other);
};

}  // namespace internal
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_TASK_H_
