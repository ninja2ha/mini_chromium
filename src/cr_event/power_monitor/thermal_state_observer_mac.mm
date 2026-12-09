// Copyright 2020 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_event/power_monitor/thermal_state_observer_mac.h"

#import <Foundation/Foundation.h>

#include "cr_base/logging/logging.h"

#include "cr_event/power_monitor/power_monitor.h"
#include "cr_event/power_monitor/power_monitor_source.h"

namespace {

cr::PowerThermalObserver::DeviceThermalState
NSProcessInfoThermalStateToDeviceThermalState(
    NSProcessInfoThermalState nsinfo_state) NS_AVAILABLE_MAC(10_10_3) {
  switch (nsinfo_state) {
    case NSProcessInfoThermalStateNominal:
      return cr::PowerThermalObserver::DeviceThermalState::kNominal;
    case NSProcessInfoThermalStateFair:
      return cr::PowerThermalObserver::DeviceThermalState::kFair;
    case NSProcessInfoThermalStateSerious:
      return cr::PowerThermalObserver::DeviceThermalState::kSerious;
    case NSProcessInfoThermalStateCritical:
      return cr::PowerThermalObserver::DeviceThermalState::kCritical;
  }
  CR_NOTREACHED();
  return cr::PowerThermalObserver::DeviceThermalState::kUnknown;
}
}

namespace cr {

ThermalStateObserverMac::ThermalStateObserverMac(
    StateUpdateCallback state_update_callback) NS_AVAILABLE_MAC(10_10_3) {
  auto on_state_change_block = ^(NSNotification* notification) {
    auto state = PowerThermalObserver::DeviceThermalState::kUnknown;
    // |thermalState| is basically a scale of power usage and its associated
    // thermal dissipation increase, from Nominal upwards, see:
    // https://developer.apple.com/library/archive/documentation/Performance/Conceptual/power_efficiency_guidelines_osx/RespondToThermalStateChanges.html
    NSProcessInfoThermalState nsinfo_state =
        [[NSProcessInfo processInfo] thermalState];
    state = NSProcessInfoThermalStateToDeviceThermalState(nsinfo_state);

    CR_DVLOG(1) << __func__ << ": "
                << PowerMonitorSource::DeviceThermalStateToString(state);
    state_update_callback.Run(state);
  };

  thermal_state_update_observer_ = [[NSNotificationCenter defaultCenter]
      addObserverForName:NSProcessInfoThermalStateDidChangeNotification
                  object:nil
                   queue:nil
              usingBlock:on_state_change_block];

  // Force a first call to grab the current status.
  on_state_change_block(nil);
}

ThermalStateObserverMac::~ThermalStateObserverMac() {
  [[NSNotificationCenter defaultCenter]
      removeObserver:thermal_state_update_observer_];
}

PowerThermalObserver::DeviceThermalState
ThermalStateObserverMac::GetCurrentThermalState() NS_AVAILABLE_MAC(10_10_3) {
  NSProcessInfoThermalState nsinfo_state =
      [[NSProcessInfo processInfo] thermalState];
  return NSProcessInfoThermalStateToDeviceThermalState(nsinfo_state);
}
}
