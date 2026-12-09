// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CREVENT_MESSAGE_LOOP_MESSAGE_PUMP_DEFAULT_H_
#define MINI_CHROMIUM_SRC_CREVENT_MESSAGE_LOOP_MESSAGE_PUMP_DEFAULT_H_

#include "cr_base/synchronization/waitable_event.h"
#include "cr_base/time/time.h"
#include "cr_base/compiler_platform.h"

#include "cr_event/event_export.h"
#include "cr_event/message_pump/message_pump.h"

namespace cr {

class CREVENT_EXPORT MessagePumpDefault : public MessagePump {
 public:
  MessagePumpDefault(const MessagePumpDefault&) = delete;
  MessagePumpDefault& operator=(const MessagePumpDefault&) = delete;

  MessagePumpDefault();
  ~MessagePumpDefault() override;

  // MessagePump methods:
  void Run(Delegate* delegate) override;
  void Quit() override;
  void ScheduleWork() override;
  void ScheduleDelayedWork(const TimeTicks& delayed_work_time) override;
#if defined(MINI_CHROMIUM_OS_APPLE)
  void SetTimerSlack(TimerSlack timer_slack) override;
#endif

 private:
  // This flag is set to false when Run should return.
  bool keep_running_;

  // Used to sleep until there is more work to do.
  WaitableEvent event_;
};

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_MESSAGE_LOOP_MESSAGE_PUMP_DEFAULT_H_
