// Copyright 2015 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_event/sequenced_task_runner_handle.h"

#include <utility>

#include "cr_base/logging/logging.h"
#include "cr_base/threading/internal/task_runner_handle_tls.h"

namespace cr {

// static
const RefPtr<SequencedTaskRunner>& SequencedTaskRunnerHandle::Get() {
  const SequencedTaskRunnerHandle* current = 
      internal::SequencedTaskRunnerHandleTLS::Get();
  CR_CHECK(current)
      << "Error: This caller requires a sequenced context (i.e. the current "
         "task needs to run from a SequencedTaskRunner). If you're in a test "
         "refer to //docs/threading_and_tasks_testing.md.";
  return current->task_runner_;
}

// static
bool SequencedTaskRunnerHandle::IsSet() {
  return !!internal::SequencedTaskRunnerHandleTLS::Get();
}

SequencedTaskRunnerHandle::SequencedTaskRunnerHandle(
    RefPtr<SequencedTaskRunner> task_runner)
    : task_runner_(std::move(task_runner)) {
  CR_DCHECK(task_runner_->RunsTasksInCurrentSequence());
  CR_DCHECK(!SequencedTaskRunnerHandle::IsSet());
  internal::SequencedTaskRunnerHandleTLS::Set(this);
}

SequencedTaskRunnerHandle::~SequencedTaskRunnerHandle() {
  CR_DCHECK(task_runner_->RunsTasksInCurrentSequence());
  CR_DCHECK(internal::SequencedTaskRunnerHandleTLS::Get() == this);
  internal::SequencedTaskRunnerHandleTLS::Set(nullptr);
}

}  // namespace cr
