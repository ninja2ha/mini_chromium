// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CREVENT_TASK_UPDATEABLE_SEQUENCED_TASK_RUNNER_H_
#define MINI_CHROMIUM_SRC_CREVENT_TASK_UPDATEABLE_SEQUENCED_TASK_RUNNER_H_

#include "cr_event/event_export.h"
#include "cr_event/task/sequenced_task_runner.h"
#include "cr_event/task/task_traits.h"

namespace cr {

// A SequencedTaskRunner whose posted tasks' priorities can be updated.
class CREVENT_EXPORT UpdateableSequencedTaskRunner : public SequencedTaskRunner {
 public:
  UpdateableSequencedTaskRunner(const UpdateableSequencedTaskRunner&) = delete;
  UpdateableSequencedTaskRunner& operator=(
      const UpdateableSequencedTaskRunner&) = delete;
  // Updates the priority for tasks posted through this TaskRunner to
  // |priority|.
  virtual void UpdatePriority(TaskPriority priority) = 0;

 protected:
  UpdateableSequencedTaskRunner() = default;
  ~UpdateableSequencedTaskRunner() override = default;
};

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_TASK_UPDATEABLE_SEQUENCED_TASK_RUNNER_H_
