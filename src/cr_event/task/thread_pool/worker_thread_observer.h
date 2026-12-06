// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_WORKER_THREAD_OBSERVER_H_
#define MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_WORKER_THREAD_OBSERVER_H_

namespace cr {

// Interface to observe entry and exit of the main function of a ThreadPool
// worker.
class WorkerThreadObserver {
 public:
  virtual ~WorkerThreadObserver() = default;

  // Invoked at the beginning of the main function of a ThreadPool worker,
  // before any task runs.
  virtual void OnWorkerThreadMainEntry() = 0;

  // Invoked at the end of the main function of a ThreadPool worker, when it
  // can no longer run tasks.
  virtual void OnWorkerThreadMainExit() = 0;
};

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_TASK_THREAD_POOL_WORKER_THREAD_OBSERVER_H_
