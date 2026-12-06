// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_POOLED_SEQUENCED_TASK_RUNNER_H_
#define MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_POOLED_SEQUENCED_TASK_RUNNER_H_

#include "cr_base/functional/callback_forward.h"
#include "cr_base/location.h"
#include "cr_base/time/time.h"

#include "cr_event/event_export.h"
#include "cr_event/task/task_traits.h"
#include "cr_event/task/thread_pool/pooled_task_runner_delegate.h"
#include "cr_event/task/thread_pool/sequence.h"
#include "cr_event/task/updateable_sequenced_task_runner.h"

namespace cr {
namespace internal {

// A task runner that runs tasks in sequence.
class CREVENT_EXPORT PooledSequencedTaskRunner
    : public UpdateableSequencedTaskRunner {
 public:
  // Constructs a PooledSequencedTaskRunner which can be used to post tasks.
  PooledSequencedTaskRunner(
      const TaskTraits& traits,
      PooledTaskRunnerDelegate* pooled_task_runner_delegate);
  PooledSequencedTaskRunner(const PooledSequencedTaskRunner&) = delete;
  PooledSequencedTaskRunner& operator=(const PooledSequencedTaskRunner&) =
      delete;

  // UpdateableSequencedTaskRunner:
  bool PostDelayedTask(const Location& from_here,
                       OnceClosure closure,
                       TimeDelta delay) override;

  bool PostNonNestableDelayedTask(const Location& from_here,
                                  OnceClosure closure,
                                  TimeDelta delay) override;

  bool RunsTasksInCurrentSequence() const override;

  void UpdatePriority(TaskPriority priority) override;

 private:
  ~PooledSequencedTaskRunner() override;

  PooledTaskRunnerDelegate* const pooled_task_runner_delegate_;

  // Sequence for all Tasks posted through this TaskRunner.
  const RefPtr<Sequence> sequence_;
};

}  // namespace internal
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_POOLED_SEQUENCED_TASK_RUNNER_H_
