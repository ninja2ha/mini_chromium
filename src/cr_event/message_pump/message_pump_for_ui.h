// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CREVENT_MESSAGE_PUMP_MESSAGE_PUMP_FOR_UI_H_
#define MINI_CHROMIUM_SRC_CREVENT_MESSAGE_PUMP_MESSAGE_PUMP_FOR_UI_H_

// This header is a forwarding header to coalesce the various platform specific
// implementations of MessagePumpForUI.

#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_OS_WIN)
#include "cr_event/message_pump/win/message_pump_win.h"
#elif defined(MINI_CHROMIUM_OS_APPLE)
#include "cr_event/message_pump/message_pump.h"
#elif defined(MINI_CHROMIUM_OS_LINUX) || defined(MINI_CHROMIUM_OS_BSD)
#include "cr_event/message_pump/message_pump_libevent.h"
#endif

namespace cr {

#if defined(MINI_CHROMIUM_OS_WIN)
// Windows defines it as-is.
using MessagePumpForUI = MessagePumpForUI;
#elif defined(MINI_CHROMIUM_OS_APPLE)
// MessagePumpForUI isn't bound to a specific impl on Mac. While each impl can
// be represented by a plain MessagePump: MessagePumpApple::Create() must be 
// used to instantiate the right impl.
using MessagePumpForUI = MessagePump;
#elif defined(MINI_CHROMIUM_OS_LINUX) || defined(MINI_CHROMIUM_OS_BSD)
using MessagePumpForUI = MessagePumpLibevent;
#else
#error Platform does not define MessagePumpForUI
#endif

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_MESSAGE_PUMP_MESSAGE_PUMP_FOR_UI_H_
