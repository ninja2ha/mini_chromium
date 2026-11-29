// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_base/logging/logging_strerror.h"

#import <Foundation/Foundation.h>
#include <stdio.h>

#include "cr_base/compiler_platform.h"

namespace cr {
namespace logging {

namespace {

std::string DescriptionFromOSStatus(OSStatus err) {
  NSError* error =
      [NSError errorWithDomain:NSOSStatusErrorDomain code:err userInfo:nil];
  return error.description.UTF8String;
}

}  // namesapce

std::string StrOSStatus(OSStatus err) {
	constexpr size_t kBufferSize = 32;
	char buf[kBufferSize] = {0};

#if defined(MINI_CHROMIUM_OS_MAC)
	std::string str = DescriptionFromOSStatus(err);
    snprintf(buf, kBufferSize, " (%d)", err);
	str += buf;
	return str;
#else
    snprintf(buf, kBufferSize, "%d", err);
	return std::string(buf);
#endif
}

}  // namespace logging
}  // namespace cr
