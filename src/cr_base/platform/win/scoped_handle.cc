// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_base/platform/win/scoped_handle.h"

typedef struct IUnknown IUnknown;  // fixs bugs with vs2017_xp
#include <windows.h>

namespace cr {
namespace win {

// Static.
bool HandleTraits::CloseHandle(HandleTraits::Handle handle) {
  return !!::CloseHandle(handle);
}

}  // namespace win
}  // namespace cr