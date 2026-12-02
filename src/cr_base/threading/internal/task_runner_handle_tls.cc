// Copyright 2016 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_base/threading/internal/task_runner_handle_tls.h"

#include "cr_base/memory/no_destructor.h"
#include "cr_base/threading/thread_local.h"

namespace cr {
namespace internal {

namespace {

cr::ThreadLocalPointer<ThreadTaskRunnerHandle>* 
thread_task_runner_handle_tls() {
  static cr::NoDestructor<cr::ThreadLocalPointer<ThreadTaskRunnerHandle>> tls;
  return tls.get();
}

cr::ThreadLocalPointer<SequencedTaskRunnerHandle>*
sequenced_task_runner_handle_tls() {
  static 
  cr::NoDestructor<cr::ThreadLocalPointer<SequencedTaskRunnerHandle>> tls;
  return tls.get();
}

}  // namespace

// -- ThreadTaskRunnerHandleTLS -----------------------------------------------

// static 
ThreadTaskRunnerHandle* ThreadTaskRunnerHandleTLS::Get() {
  return thread_task_runner_handle_tls()->Get();
}

// static
void ThreadTaskRunnerHandleTLS::Set(
    ThreadTaskRunnerHandle* task_runner_handle) {
  thread_task_runner_handle_tls()->Set(task_runner_handle);
}

// -- SequencedTaskRunnerHandleTLS --------------------------------------------

// static 
SequencedTaskRunnerHandle* SequencedTaskRunnerHandleTLS::Get() {
  return sequenced_task_runner_handle_tls()->Get();
}

// static
void SequencedTaskRunnerHandleTLS::Set(
    SequencedTaskRunnerHandle* task_runner_handle) {
  sequenced_task_runner_handle_tls()->Set(task_runner_handle);
}

}  // namespace internal
}  // namespace cr
