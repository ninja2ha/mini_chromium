// Copyright 2017 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRBASE_NUMERICS_RANGES_H_
#define MINI_CHROMIUM_SRC_CRBASE_NUMERICS_RANGES_H_

#include <algorithm>
#include <cmath>

namespace cr {

// To be replaced with std::clamp() from C++17, someday.
template <class T>
constexpr const T& ClampToRange(const T& value, const T& min, const T& max) {
  return std::min(std::max(value, min), max);
}

template <class T>
constexpr bool IsValueInRange(const T& value, const T& min, const T& max) {
  return (value >= min && value <= max);
}

template <typename T>
constexpr bool IsApproximatelyEqual(T lhs, T rhs, T tolerance) {
  static_assert(std::is_arithmetic<T>::value, "Argument must be arithmetic");
  return std::abs(rhs - lhs) <= tolerance;
}

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_NUMERICS_RANGES_H_