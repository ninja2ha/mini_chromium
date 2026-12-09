// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_event/power_monitor/power_monitor_device_source.h"

#include "cr_base/compiler_platform.h"

namespace cr {

PowerMonitorDeviceSource::PowerMonitorDeviceSource() {
#if defined(MINI_CHROMIUM_OS_APPLE)
  PlatformInit();
#endif
}

PowerMonitorDeviceSource::~PowerMonitorDeviceSource() {
#if defined(MINI_CHROMIUM_OS_APPLE)
  PlatformDestroy();
#endif
}

}  // namespace cr
