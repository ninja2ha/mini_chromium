// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_POOLED_PARALLEL_TASK_RUNNER_H_
#define MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_POOLED_PARALLEL_TASK_RUNNER_H_

#include "cr_base/functional/callback_forward.h"
#include "cr_base/containers/flat_set.h"
#include "cr_base/location.h"
#include "cr_base/time/time.h"

#include "cr_event/event_export.h"
#include "cr_event/task/common/checked_lock.h"
#include "cr_event/task/task_traits.h"
#include "cr_event/task/task_runner.h"

namespace cr {
namespace internal {

class Sequence;
class PooledTaskRunnerDelegate;

// A task runner that runs tasks in parallel.
class CREVENT_EXPORT PooledParallelTaskRunner : public TaskRunner {
 public:
  // Constructs a PooledParallelTaskRunner which can be used to post tasks.
  PooledParallelTaskRunner(
      const TaskTraits& traits,
      PooledTaskRunnerDelegate* pooled_task_runner_delegate);
  PooledParallelTaskRunner(const PooledParallelTaskRunner&) = delete;
  PooledParallelTaskRunner& operator=(const PooledParallelTaskRunner&) = delete;

  // TaskRunner:
  bool PostDelayedTask(const Location& from_here,
                       OnceClosure closure,
                       TimeDelta delay) override;

  // Removes |sequence| from |sequences_|.
  void UnregisterSequence(Sequence* sequence);

 private:
  ~PooledParallelTaskRunner() override;

  const TaskTraits traits_;
  PooledTaskRunnerDelegate* const pooled_task_runner_delegate_;

  CheckedLock lock_;

  // List of alive Sequences instantiated by this PooledParallelTaskRunner.
  // Sequences are added when they are instantiated, and removed when they are
  // destroyed.
  cr::FlatSet<Sequence*> sequences_; // GUARDED_BY(lock_)
};

}  // namespace internal
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_POOLED_PARALLEL_TASK_RUNNER_H_
