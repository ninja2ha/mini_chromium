// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRBASE_POSIX_CAN_LOWER_NICE_TO_H_
#define MINI_CHROMIUM_SRC_CRBASE_POSIX_CAN_LOWER_NICE_TO_H_

namespace cr {
namespace internal {

// Returns true if lowering the nice value of a process or thread to
// |nice_value| using setpriority() or nice() should succeed. Note: A lower nice
// value means a higher priority.
bool CanLowerNiceTo(int nice_value);

}  // namespace internal
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_POSIX_CAN_LOWER_NICE_TO_H_