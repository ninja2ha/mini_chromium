// Copyright 2020 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CREVENT_POWER_MONITOR_THERMAL_STATE_OBSERVER_MAC_H_
#define MINI_CHROMIUM_SRC_CREVENT_POWER_MONITOR_THERMAL_STATE_OBSERVER_MAC_H_

#include <objc/objc.h>
#include <memory>

#include "cr_base/functional/callback.h"

#include "cr_event/event_export.h"
#include "cr_event/power_monitor/power_observer.h"

namespace cr {

// This class is used to listen for the thermal state change notification
// NSProcessInfoThermalStateDidChangeNotification, routing it to
// PowerMonitorSource.
class CREVENT_EXPORT ThermalStateObserverMac {
 public:
  using StateUpdateCallback =
      cr::RepeatingCallback<void(PowerThermalObserver::DeviceThermalState)>;

  explicit ThermalStateObserverMac(StateUpdateCallback state_update_callback);
  ~ThermalStateObserverMac();

  PowerThermalObserver::DeviceThermalState GetCurrentThermalState();

 private:
  id thermal_state_update_observer_;
};

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_POWER_MONITOR_THERMAL_STATE_OBSERVER_MAC_H_
