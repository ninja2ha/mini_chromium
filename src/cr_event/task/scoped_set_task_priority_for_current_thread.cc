// Copyright 2016 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_event/task/scoped_set_task_priority_for_current_thread.h"

#include "cr_base/logging/logging.h"
#include "cr_base/memory/no_destructor.h"
#include "cr_base/threading/thread_local.h"

namespace cr {
namespace internal {

namespace {

ThreadLocalPointer<const TaskPriority>* tls_task_priority_for_current_thread() {
  static cr::NoDestructor<ThreadLocalPointer<const TaskPriority>> tls;
  return tls.get();
}

}  // namespace

ScopedSetTaskPriorityForCurrentThread::ScopedSetTaskPriorityForCurrentThread(
    TaskPriority priority)
    : priority_(priority) {
  CR_DCHECK(!tls_task_priority_for_current_thread()->Get());
  tls_task_priority_for_current_thread()->Set(&priority_);
}

ScopedSetTaskPriorityForCurrentThread::
    ~ScopedSetTaskPriorityForCurrentThread() {
  CR_DCHECK(&priority_ == tls_task_priority_for_current_thread()->Get());
  tls_task_priority_for_current_thread()->Set(nullptr);
}

TaskPriority GetTaskPriorityForCurrentThread() {
  const TaskPriority* priority =
      tls_task_priority_for_current_thread()->Get();
  return priority ? *priority : TaskPriority::USER_BLOCKING;
}

}  // namespace internal
}  // namespace cr
