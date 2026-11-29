// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_base/logging/logging.h"

#import <Foundation/Foundation.h>

#include <CoreFoundation/CoreFoundation.h>
#include <mach-o/dyld.h>
#include <mach/mach.h>
#include <mach/mach_time.h>
#include <os/log.h>
#include <stddef.h>

#include <vector>

namespace cr {
namespace logging {

namespace {

// Convert the supplied CFString into the specified encoding, and return it as
// an STL string of the template type.  Returns an empty string on failure.
//
// Do not assert in this function since it is used by the asssertion code!
template<typename StringType>
static StringType CFStringToSTLStringWithEncodingT(CFStringRef cfstring,
                                                   CFStringEncoding encoding) {
  CFIndex length = CFStringGetLength(cfstring);
  if (length == 0)
    return StringType();

  CFRange whole_string = CFRangeMake(0, length);
  CFIndex out_size;
  CFIndex converted = CFStringGetBytes(cfstring,
                                       whole_string,
                                       encoding,
                                       0,      // lossByte
                                       false,  // isExternalRepresentation
                                       NULL,   // buffer
                                       0,      // maxBufLen
                                       &out_size);
  if (converted == 0 || out_size == 0)
    return StringType();

  // out_size is the number of UInt8-sized units needed in the destination.
  // A buffer allocated as UInt8 units might not be properly aligned to
  // contain elements of StringType::value_type.  Use a container for the
  // proper value_type, and convert out_size by figuring the number of
  // value_type elements per UInt8.  Leave room for a NUL terminator.
  typename StringType::size_type elements =
      out_size * sizeof(UInt8) / sizeof(typename StringType::value_type) + 1;

  std::vector<typename StringType::value_type> out_buffer(elements);
  converted = CFStringGetBytes(cfstring,
                               whole_string,
                               encoding,
                               0,      // lossByte
                               false,  // isExternalRepresentation
                               reinterpret_cast<UInt8*>(&out_buffer[0]),
                               out_size,
                               NULL);  // usedBufLen
  if (converted == 0)
    return StringType();

  out_buffer[elements - 1] = '\0';
  return StringType(&out_buffer[0], elements - 1);
}
}  // namespace

void OutputDebugString(LogSeverity severity, const std::string& str) {
  // Log roughly the same way that CFLog() and NSLog() would. See 10.10.5
  // CF-1153.18/CFUtilities.c __CFLogCString().
  CFBundleRef main_bundle = CFBundleGetMainBundle();
  CFStringRef main_bundle_id_cf =
      main_bundle ? CFBundleGetIdentifier(main_bundle) : nullptr;
  std::string main_bundle_id =
      main_bundle_id_cf ? 
          CFStringToSTLStringWithEncodingT<std::string>(
              main_bundle_id_cf, kCFStringEncodingUTF8)
          : std::string("");

  const class OSLog {
    public:
    explicit OSLog(const char* subsystem)
        : os_log_(subsystem ? os_log_create(subsystem, "common")
                            : OS_LOG_DEFAULT) {}
    OSLog(const OSLog&) = delete;
    OSLog& operator=(const OSLog&) = delete;
    ~OSLog() {
      if (os_log_ != OS_LOG_DEFAULT) {
        os_release(os_log_);
      }
    }
    os_log_t get() const { return os_log_; }

    private:
    os_log_t os_log_;
  } log(main_bundle_id.empty() ? nullptr : main_bundle_id.c_str());
  const os_log_type_t os_log_type = [](LogSeverity severity) {
    if (severity < 0)
      severity = kLogVerbose;
    switch (severity) {
      case kLogInfo:
        return OS_LOG_TYPE_INFO;
      case kLogWarning:
        return OS_LOG_TYPE_DEFAULT;
      case kLogError:
        return OS_LOG_TYPE_ERROR;
      case kLogFatal:
        return OS_LOG_TYPE_FAULT;
      case kLogVerbose:
        return OS_LOG_TYPE_DEBUG;
      default:
        return OS_LOG_TYPE_DEFAULT;
    }
  }(severity);
  os_log_with_type(log.get(), os_log_type, "%{public}s", str.c_str());
}

}  // namespace logging
}  // namespace cr