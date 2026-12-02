// Copyright 2016 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRBASE_PLATFORM_APPLE_SCOPED_DISPATCH_OBJECT_H_
#define MINI_CHROMIUM_SRC_CRBASE_PLATFORM_APPLE_SCOPED_DISPATCH_OBJECT_H_

#include <dispatch/dispatch.h>

#include "cr_base/platform/apple/scoped_typeref.h"

namespace cr {
namespace apple {

namespace internal {

template <typename T>
struct ScopedDispatchObjectTraits {
  static constexpr T InvalidValue() { return nullptr; }
  static T Retain(T object) {
    dispatch_retain(object);
    return object;
  }
  static void Release(T object) {
    dispatch_release(object);
  }
};

}  // namepsace internal

template <typename T>
using ScopedDispatchObject =
    ScopedTypeRef<T, internal::ScopedDispatchObjectTraits<T>>;

}  // namespace apple
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_PLATFORM_APPLE_SCOPED_DISPATCH_OBJECT_H_
