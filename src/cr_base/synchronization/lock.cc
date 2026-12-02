// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 61.0.3163.141

// This file is used for debugging assertion support.  The Lock class
// is functionally a wrapper around the LockImpl class, so the only
// real intelligence in the class is in the debugging logic.

#include "cr_base/synchronization/lock.h"

#include "cr_base/logging/logging.h"

namespace cr {

#if CR_DCHECK_IS_ON()

Lock::Lock() : lock_() {
}

Lock::~Lock() {
  CR_DCHECK(owning_thread_ref_.is_null());
}

void Lock::AssertAcquired() const {
  CR_DCHECK(owning_thread_ref_ == PlatformThread::CurrentRef());
}

void Lock::CheckHeldAndUnmark() {
  CR_DCHECK(owning_thread_ref_ == PlatformThread::CurrentRef());
  owning_thread_ref_ = PlatformThreadRef();
}

void Lock::CheckUnheldAndMark() {
  CR_DCHECK(owning_thread_ref_.is_null());
  owning_thread_ref_ = PlatformThread::CurrentRef();
}

#endif  // CR_DCHECK_IS_ON()

}  // namespace cr