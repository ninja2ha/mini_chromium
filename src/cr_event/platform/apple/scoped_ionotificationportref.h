// Copyright 2016 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CREVENT_PLATFORM_APPLE_SCOPED_IONOTIFICATIONPORTREF_H_
#define MINI_CHROMIUM_SRC_CREVENT_PLATFORM_APPLE_SCOPED_IONOTIFICATIONPORTREF_H_

#include <IOKit/IOKitLib.h>

#include "cr_base/util/scoped_generic.h"

namespace cr {
namespace apple {

namespace internal {

struct ScopedIONotificationPortRefTraits {
  static IONotificationPortRef InvalidValue() { return nullptr; }
  static void Free(IONotificationPortRef object) {
    IONotificationPortDestroy(object);
  }
};

}  // namepsace internal

using ScopedIONotificationPortRef =
    ScopedGeneric<IONotificationPortRef,
                  internal::ScopedIONotificationPortRefTraits>;

}  // namespace apple
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_PLATFORM_APPLE_SCOPED_IONOTIFICATIONPORTREF_H_
