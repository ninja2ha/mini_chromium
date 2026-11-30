// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_base/util/scoped_clear_last_error.h"

#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_OS_WIN)
typedef struct IUnknown IUnknown; // fix bugs in vs2017_xp
#include <windows.h>
#endif  // defined(MINI_CHROMIUM_OS_WIN)

namespace cr {

#if defined(MINI_CHROMIUM_OS_WIN)
  ScopedClearLastError::ScopedClearLastError()
    : ScopedClearLastErrorBase(), last_system_error_(::GetLastError()) {
  ::SetLastError(0);
}

ScopedClearLastError::~ScopedClearLastError() {
  ::SetLastError(last_system_error_);
}
#endif  // defined(MINI_CHROMIUM_OS_WIN)

}  // namespace cr
