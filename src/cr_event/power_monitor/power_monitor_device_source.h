// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CREVENT_POWER_MONITOR_POWER_MONITOR_DEVICE_SOURCE_H_
#define MINI_CHROMIUM_SRC_CREVENT_POWER_MONITOR_POWER_MONITOR_DEVICE_SOURCE_H_

#include <memory>
#include <vector>

#include "cr_base/compiler_platform.h"

#include "cr_event/event_export.h"
#include "cr_event/power_monitor/power_monitor_source.h"
#include "cr_event/power_monitor/power_observer.h"

#if defined(MINI_CHROMIUM_OS_WIN)
#include "cr_event/platform/win/windows_types.h"
#endif  // !MINI_CHROMIUM_OS_WIN

#if defined(MINI_CHROMIUM_OS_MAC)
#include <IOKit/IOTypes.h>

#include "cr_base/platform/apple/scoped_cftyperef.h"
#include "cr_event/platform/apple/scoped_ionotificationportref.h"
#include "cr_event/power_monitor/thermal_state_observer_mac.h"
#endif

#if defined(MINI_CHROMIUM_OS_IOS)
#include <objc/runtime.h>
#endif  // MINI_CHROMIUM_OS_IOS

namespace cr {

// A class used to monitor the power state change and notify the observers about
// the change event.
class CREVENT_EXPORT PowerMonitorDeviceSource : public PowerMonitorSource {
 public:
  PowerMonitorDeviceSource(const PowerMonitorDeviceSource&) = delete;
  PowerMonitorDeviceSource& operator=(const PowerMonitorDeviceSource&) = delete;

  PowerMonitorDeviceSource();
  ~PowerMonitorDeviceSource() override;

 private:
#if defined(MINI_CHROMIUM_OS_WIN)
  // Represents a message-only window for power message handling on Windows.
  // Only allow PowerMonitor to create it.
  class PowerMessageWindow {
   public:
    PowerMessageWindow();
    ~PowerMessageWindow();

   private:
    static LRESULT CALLBACK WndProcThunk(HWND hwnd,
                                         UINT message,
                                         WPARAM wparam,
                                         LPARAM lparam);
    // Instance of the module containing the window procedure.
    HMODULE instance_;
    // A hidden message-only window.
    HWND message_hwnd_;
  };
#endif  // MINI_CHROMIUM_OS_WIN

#if defined(MINI_CHROMIUM_OS_APPLE)
  void PlatformInit();
  void PlatformDestroy();
#endif  // MINI_CHROMIUM_OS_APPLE

#if defined(MINI_CHROMIUM_OS_MAC)
  // Callback from IORegisterForSystemPower(). |refcon| is the |this| pointer.
  static void SystemPowerEventCallback(void* refcon,
                                       io_service_t service,
                                       natural_t message_type,
                                       void* message_argument);
#endif  // MINI_CHROMIUM_OS_MAC

  // Platform-specific method to check whether the system is currently
  // running on battery power.  Returns true if running on batteries,
  // false otherwise.
  bool IsOnBatteryPower() override;

#if defined(MINI_CHROMIUM_OS_MAC)
  // PowerMonitorSource:
  PowerThermalObserver::DeviceThermalState GetCurrentThermalState() override;

  // Reference to the system IOPMrootDomain port.
  io_connect_t power_manager_port_ = IO_OBJECT_NULL;

  // Notification port that delivers power (sleep/wake) notifications.
  apple::ScopedIONotificationPortRef notification_port_;

  // Notifier reference for the |notification_port_|.
  io_object_t notifier_ = IO_OBJECT_NULL;

  // Run loop source to observe power-source-change events.
  apple::ScopedCFTypeRef<CFRunLoopSourceRef> power_source_run_loop_source_;

  // Observer of thermal state events: critical temperature etc.
  std::unique_ptr<ThermalStateObserverMac> thermal_state_observer_;
#endif

#if defined(MINI_CHROMIUM_OS_IOS)
  // Holds pointers to system event notification observers.
  std::vector<id> notification_observers_;
#endif

#if defined(MINI_CHROMIUM_OS_WIN)
  PowerMessageWindow power_message_window_;
#endif
};

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_POWER_MONITOR_POWER_MONITOR_DEVICE_SOURCE_H_
