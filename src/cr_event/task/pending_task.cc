// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_event/task/pending_task.h"

#include "cr_base/strings/stringprintf.h"

namespace cr {

PendingTask::PendingTask() = default;

PendingTask::PendingTask(const Location& posted_from,
                         OnceClosure task,
                         TimeTicks delayed_run_time,
                         Nestable nestable)
    : task(std::move(task)),
      posted_from(posted_from),
      delayed_run_time(delayed_run_time),
      nestable(nestable) {}

PendingTask::PendingTask(PendingTask&& other) = default;

PendingTask::~PendingTask() = default;

PendingTask& PendingTask::operator=(PendingTask&& other) = default;

bool PendingTask::operator<(const PendingTask& other) const {
  // Since the top of a priority queue is defined as the "greatest" element, we
  // need to invert the comparison here.  We want the smaller time to be at the
  // top of the heap.

  if (delayed_run_time < other.delayed_run_time)
    return false;

  if (delayed_run_time > other.delayed_run_time)
    return true;

  // If the times happen to match, then we use the sequence number to decide.
  // Compare the difference to support integer roll-over.
  return (sequence_num - other.sequence_num) > 0;
}

std::string PendingTask::ToString() const {
#if defined(MINI_CHROMIUM_ARCH_CPU_32_BITS)
  std::string r = cr::StringPrintf("task_seq{%d}, ",sequence_num);
#else
  CR_DCHECK(sizeof(sequence_num) == 8);
  std::string r = cr::StringPrintf("task_seq{%ll}, ", sequence_num);
#endif
  r += posted_from.ToString();
  return r;
}

}  // namespace cr