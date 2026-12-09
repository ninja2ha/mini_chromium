// Copyright 2019 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CREVENT_MESSAGE_PUMP_MESSAGE_PUMP_TYPE_H_
#define MINI_CHROMIUM_SRC_CREVENT_MESSAGE_PUMP_MESSAGE_PUMP_TYPE_H_

#include "cr_base/compiler_platform.h"

namespace cr {

// A MessagePump has a particular type, which indicates the set of
// asynchronous events it may process in addition to tasks and timers.

enum class MessagePumpType {
  // This type of pump only supports tasks and timers.
  DEFAULT,

  // This type of pump also supports native UI events (e.g., Windows
  // messages).
  UI,

  // User provided implementation of MessagePump interface
  CUSTOM,

  // This type of pump also supports asynchronous IO.
  IO,

#if defined(MINI_CHROMIUM_OS_APPLE)
  // This type of pump is backed by a NSRunLoop. This is only for use on
  // OSX and IOS.
  NS_RUNLOOP,
#endif  // defined(MINI_CHROMIUM_OS_APPLE)

#if defined(MINI_CHROMIUM_OS_WIN)
  // This type of pump supports WM_QUIT messages in addition to other native
  // UI events. This is only for use on windows.
  UI_WITH_WM_QUIT_SUPPORT,
#endif  // defined(MINI_CHROMIUM_OS_WIN)
};

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_MESSAGE_PUMP_MESSAGE_PUMP_TYPE_H_
