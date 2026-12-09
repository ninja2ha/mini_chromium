// Copyright (c) 2010 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 81.0.4044.156

#include "cr_base/platform/apple/scoped_nsautorelease_pool.h"

#import <Foundation/Foundation.h>

#include "cr_base/logging/logging.h"

namespace cr {
namespace apple {

ScopedNSAutoreleasePool::ScopedNSAutoreleasePool()
    : autorelease_pool_([[NSAutoreleasePool alloc] init]) {
  CR_DCHECK(autorelease_pool_);
}

ScopedNSAutoreleasePool::~ScopedNSAutoreleasePool() {
  [autorelease_pool_ drain];
}

// Cycle the internal pool, allowing everything there to get cleaned up and
// start anew.
void ScopedNSAutoreleasePool::Recycle() {
  [autorelease_pool_ drain];
  autorelease_pool_ = [[NSAutoreleasePool alloc] init];
  CR_DCHECK(autorelease_pool_);
}

}  // namespace apple
}  // namespace cr
