// Copyright 2012 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_base/platform/apple/foundation_util.h"

#include "cr_base/files/file_path.h"

namespace cr {
namespace apple {

static const char* base_bundle_id;

const char* BaseBundleID() {
  if (base_bundle_id) {
    return base_bundle_id;
  }
  return "org.chromium.base";
}

NSURL* FilePathToNSURL(const FilePath& path) {
  if (NSString* path_string = FilePathToNSString(path)) {
    return [NSURL fileURLWithPath:path_string];
  }
  return nil;
}

NSString* FilePathToNSString(const FilePath& path) {
  if (path.empty()) {
    return nil;
  }
  return @(path.value().c_str());  // @() does UTF8 conversion.
}

FilePath NSStringToFilePath(NSString* str) {
  if (!str.length) {
    return FilePath();
  }
  return FilePath(str.fileSystemRepresentation);
}

FilePath NSURLToFilePath(NSURL* url) {
  if (!url.fileURL) {
    return FilePath();
  }
  return NSStringToFilePath(url.path);
}

}  // namesapce apple
}  // namesapce cr
