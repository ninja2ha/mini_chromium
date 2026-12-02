// Copyright 2025 Ninja2ha. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CRBASE_PLATFORM_WIN_WIN_UTIL_H_
#define MINI_CHROMIUM_SRC_CRBASE_PLATFORM_WIN_WIN_UTIL_H_

#include "cr_base/base_export.h"
#include "cr_base/platform/win/windows_types.h"

namespace cr {
namespace win {

CRBASE_EXPORT HMODULE CurrentModule();
CRBASE_EXPORT HMODULE GetNtDllModule();
CRBASE_EXPORT HMODULE GetKernel32Module();
CRBASE_EXPORT HMODULE GetKernelBaseModule();

} // namespace win
} // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_PLATFORM_WIN_WIN_UTIL_H_
