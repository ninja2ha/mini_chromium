// Copyright 2016 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_event/task/thread_pool/worker_thread_stack.h"

#include "cr_base/logging/logging.h"
#include "cr_base/stl_util.h"

#include "cr_event/task/thread_pool/worker_thread.h"

namespace cr {
namespace internal {

WorkerThreadStack::WorkerThreadStack() = default;

WorkerThreadStack::~WorkerThreadStack() = default;

void WorkerThreadStack::Push(WorkerThread* worker) {
  CR_DCHECK(!Contains(worker)) << "WorkerThread already on stack";
  if (!IsEmpty())
    stack_.back()->BeginUnusedPeriod();
  stack_.push_back(worker);
}

WorkerThread* WorkerThreadStack::Pop() {
  if (IsEmpty())
    return nullptr;
  WorkerThread* const worker = stack_.back();
  stack_.pop_back();
  if (!IsEmpty())
    stack_.back()->EndUnusedPeriod();
  return worker;
}

WorkerThread* WorkerThreadStack::Peek() const {
  if (IsEmpty())
    return nullptr;
  return stack_.back();
}

bool WorkerThreadStack::Contains(const WorkerThread* worker) const {
  return cr::contains(stack_, worker);
}

void WorkerThreadStack::Remove(const WorkerThread* worker) {
  CR_DCHECK(!IsEmpty());
  CR_DCHECK(worker != stack_.back());
  // //ranges::find(stack_, worker);
  auto it = std::find(stack_.begin(), stack_.end(), worker);
  CR_DCHECK(it != stack_.end());
  CR_DCHECK(TimeTicks() != (*it)->GetLastUsedTime());
  stack_.erase(it);
}

}  // namespace internal
}  // namespace cr
