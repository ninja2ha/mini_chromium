// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CREVENT_POWER_MONITOR_POWER_MONITOR_SOURCE_H_
#define MINI_CHROMIUM_SRC_CREVENT_POWER_MONITOR_POWER_MONITOR_SOURCE_H_

#include "cr_base/memory/ref_counted.h"
#include "cr_base/synchronization/lock.h"
#include "cr_base/compiler_platform.h"

#include "cr_event/event_export.h"
#include "cr_event/power_monitor/power_observer.h"

namespace cr {

// Communicates power state changes to the power monitor.
class CREVENT_EXPORT PowerMonitorSource {
 public:
  PowerMonitorSource(const PowerMonitorSource&) = delete;
  PowerMonitorSource& operator=(const PowerMonitorSource&) = delete;

  PowerMonitorSource();
  virtual ~PowerMonitorSource();

  // Normalized list of power events.
  enum PowerEvent {
    POWER_STATE_EVENT,  // The Power status of the system has changed.
    SUSPEND_EVENT,      // The system is being suspended.
    RESUME_EVENT        // The system is being resumed.
  };

  // Reads the current DeviceThermalState, if available on the platform.
  // Otherwise, returns kUnknown.
  virtual PowerThermalObserver::DeviceThermalState GetCurrentThermalState();

  // Update the result of thermal state.
  virtual void SetCurrentThermalState(
      PowerThermalObserver::DeviceThermalState state);

  // Platform-specific method to check whether the system is currently
  // running on battery power.
  virtual bool IsOnBatteryPower() = 0;

  static const char* DeviceThermalStateToString(
      PowerThermalObserver::DeviceThermalState state);

 protected:
  // Friend function that is allowed to access the protected ProcessPowerEvent.
  friend void ProcessPowerEventHelper(PowerEvent);

  // Process*Event should only be called from a single thread, most likely
  // the UI thread or, in child processes, the IO thread.
  static void ProcessPowerEvent(PowerEvent event_id);
  static void ProcessThermalEvent(
      PowerThermalObserver::DeviceThermalState new_thermal_state);
};

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_POWER_MONITOR_POWER_MONITOR_SOURCE_H_
