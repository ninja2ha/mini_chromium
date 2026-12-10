// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CREVENT_TIME_CLOCK_H_
#define MINI_CHROMIUM_SRC_CREVENT_TIME_CLOCK_H_

#include "cr_base/time/time.h"

#include "cr_event/event_export.h"

namespace cr {

// A Clock is an interface for objects that vend Times.  It is
// intended to be able to test the behavior of classes with respect to
// time.
//
// See DefaultClock (base/time/default_clock.h) for the default
// implementation that simply uses Time::Now().
//
// (An implementation that uses Time::SystemTime() should be added as
// needed.)
//
// See SimpleTestClock (base/test/simple_test_clock.h) for a simple
// test implementation.
//
// See TickClock (base/time/tick_clock.h) for the equivalent interface for
// TimeTicks.
class CREVENT_EXPORT Clock {
 public:
  virtual ~Clock();

  // Now() must be safe to call from any thread.  The caller cannot
  // make any ordering assumptions about the returned Time.  For
  // example, the system clock may change to an earlier time.
  virtual Time Now() const = 0;

  // Returns a shared instance of DefaultClock. This is thread-safe.
  static Clock* GetDefault();
};

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_TIME_CLOCK_H_
