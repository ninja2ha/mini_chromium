// Copyright 2016 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRBASE_THREADING_INTERNAL_TASK_RUNNER_HANDLE_TLS_H_
#define MINI_CHROMIUM_SRC_CRBASE_THREADING_INTERNAL_TASK_RUNNER_HANDLE_TLS_H_

#include "cr_base/base_export.h"
#include "cr_base/compiler_specific.h"

namespace cr {

class ThreadTaskRunnerHandle;
class SequencedTaskRunnerHandle;

namespace internal {

class CRBASE_EXPORT ThreadTaskRunnerHandleTLS {
 public:
  ThreadTaskRunnerHandleTLS() = delete;
  ThreadTaskRunnerHandleTLS(const ThreadTaskRunnerHandleTLS&) = delete;
  ThreadTaskRunnerHandleTLS& operator=(
      const ThreadTaskRunnerHandleTLS&) = delete;

  // Returns the ThreadTaskRunnerHandle bound to the current thread.
  static ThreadTaskRunnerHandle* Get() CR_WARN_UNUSED_RESULT;

  // Sets SingleThreadTaskRunner for the current thread.
  static void Set(ThreadTaskRunnerHandle* task_runner_handle);
};

class CRBASE_EXPORT SequencedTaskRunnerHandleTLS {
public:
  SequencedTaskRunnerHandleTLS() = delete;
  SequencedTaskRunnerHandleTLS(const SequencedTaskRunnerHandleTLS&) = delete;
  SequencedTaskRunnerHandleTLS& operator=(
    const SequencedTaskRunnerHandleTLS&) = delete;

  // Returns the SequencedTaskRunnerHandle bound to the current thread.
  static SequencedTaskRunnerHandle* Get() CR_WARN_UNUSED_RESULT;

  // Sets SequencedTaskRunner for the current thread.
  static void Set(SequencedTaskRunnerHandle* task_runner_handle);
};

}  // namespace internal
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_THREADING_INTERNAL_TASK_RUNNER_HANDLE_TLS_H_
