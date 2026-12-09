// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 81.0.4044.156

#ifndef MINI_CHROMIUM_SRC_CRBASE_PLATFORM_APPLE_MAC_UTIL_H_
#define MINI_CHROMIUM_SRC_CRBASE_PLATFORM_APPLE_MAC_UTIL_H_

#include "cr_base/base_export.h"

namespace cr {
namespace apple {

// Returns the system's macOS major and minor version numbers combined into an
// integer value. For example, for macOS Sierra this returns 1012, and for macOS
// Big Sur it returns 1100. Note that the accuracy returned by this function is
// as granular as the major version number of Darwin.
CRBASE_EXPORT int MacOSVersion();

}  // namesapce apple
}  // namesapce cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_PLATFORM_APPLE_MAC_UTIL_H_
