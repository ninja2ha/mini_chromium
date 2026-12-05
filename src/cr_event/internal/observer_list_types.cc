// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_event/internal/observer_list_types.h"

namespace cr {

CheckedObserver::CheckedObserver() {}
CheckedObserver::~CheckedObserver() = default;

bool CheckedObserver::IsInObserverList() const {
  return factory_.HasWeakPtrs();
}

}  // namespace CR
