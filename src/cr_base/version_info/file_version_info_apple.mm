// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_base/version_info/file_version_info_apple.h"

#import <Foundation/Foundation.h>

#include "cr_base/files/file_path.h"
#include "cr_base/platform/apple/bundle_locations.h"
#include "cr_base/platform/apple/foundation_util.h"
#include "cr_base/strings/sys_string_conversions.h"
#include "cr_base/compiler_platform.h"

namespace cr {

FileVersionInfoApple::FileVersionInfoApple(NSBundle *bundle)
    : bundle_([bundle retain]) {
}

FileVersionInfoApple::~FileVersionInfoApple() {}

// static
std::unique_ptr<FileVersionInfo>
FileVersionInfo::CreateFileVersionInfoForCurrentModule() {
  return CreateFileVersionInfo(apple::FrameworkBundlePath());
}

// static
std::unique_ptr<FileVersionInfo> FileVersionInfo::CreateFileVersionInfo(
    const FilePath& file_path) {
  NSString* path = SysUTF8ToNSString(file_path.value());
  NSBundle* bundle = [NSBundle bundleWithPath:path];
  return std::make_unique<FileVersionInfoApple>(bundle);
}

std::u16string FileVersionInfoApple::company_name() {
  return std::u16string();
}

std::u16string FileVersionInfoApple::company_short_name() {
  return std::u16string();
}

std::u16string FileVersionInfoApple::internal_name() {
  return std::u16string();
}

std::u16string FileVersionInfoApple::product_name() {
  return GetString16Value(kCFBundleNameKey);
}

std::u16string FileVersionInfoApple::product_short_name() {
  return GetString16Value(kCFBundleNameKey);
}

std::u16string FileVersionInfoApple::product_version() {
  // On OS X, CFBundleVersion is used by LaunchServices, and must follow
  // specific formatting rules, so the four-part Chrome version is in
  // CFBundleShortVersionString. On iOS, both have a policy-enfoced limit
  // of three version components, so the full version is stored in a custom
  // key (CrBundleVersion) falling back to CFBundleVersion if not present.
#if defined(MINI_CHROMIUM_OS_IOS)
  std::u16string version(GetString16Value(CFSTR("CrBundleVersion")));
  if (version.length() > 0)
    return version;
  return GetString16Value(CFSTR("CFBundleVersion"));
#else
  return GetString16Value(CFSTR("CFBundleShortVersionString"));
#endif  // defined(MINI_CHROMIUM_OS_IOS)
}

std::u16string FileVersionInfoApple::file_description() {
  return std::u16string();
}

std::u16string FileVersionInfoApple::file_version() {
  return product_version();
}

std::u16string FileVersionInfoApple::original_filename() {
  return GetString16Value(kCFBundleNameKey);
}

std::u16string FileVersionInfoApple::special_build() {
  return std::u16string();
}

std::u16string FileVersionInfoApple::GetString16Value(CFStringRef name) {
  if (bundle_) {
    NSString *ns_name = apple::CFToNSCast(name);
    NSString* value = [bundle_ objectForInfoDictionaryKey:ns_name];
    if (value) {
      return cr::SysNSStringToUTF16(value);
    }
  }
  return std::u16string();
}

}  // namespace cr