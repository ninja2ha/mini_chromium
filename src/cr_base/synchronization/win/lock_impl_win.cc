// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_base/synchronization/lock_impl.h"

// fix bugs in vs2017_xp
typedef struct IUnknown IUnknown;
#include <windows.h>  

namespace cr {
namespace internal {

LockImpl::LockImpl() {
  ::InitializeCriticalSectionAndSpinCount(
      cr::win::ToNativeType(&native_handle_), 2000);
}

LockImpl::~LockImpl() {
  ::DeleteCriticalSection(
      cr::win::ToNativeType(&native_handle_));
}

void LockImpl::LockInternalWithTracking() {
  ::EnterCriticalSection(
      cr::win::ToNativeType(&native_handle_));
}

bool LockImpl::Try() {
  return !!::TryEnterCriticalSection(
      cr::win::ToNativeType(&native_handle_));
}

void LockImpl::Unlock() {
  ::LeaveCriticalSection(
      cr::win::ToNativeType(&native_handle_));
}

}  // namespace internal
}  // namespace cr