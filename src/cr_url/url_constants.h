// Copyright 2014 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CRURL_URL_CONSTANTS_H_
#define MINI_CHROMIUM_SRC_CRURL_URL_CONSTANTS_H_

#include <stddef.h>

#include "cr_url/url_export.h"

namespace cr {
namespace url {

CRURL_EXPORT extern const char kAboutBlankURL[];
CRURL_EXPORT extern const char16_t kAboutBlankURL16[];
CRURL_EXPORT extern const char kAboutSrcdocURL[];
CRURL_EXPORT extern const char16_t kAboutSrcdocURL16[];

CRURL_EXPORT extern const char kAboutBlankPath[];
CRURL_EXPORT extern const char16_t kAboutBlankPath16[];
CRURL_EXPORT extern const char kAboutSrcdocPath[];
CRURL_EXPORT extern const char16_t kAboutSrcdocPath16[];

CRURL_EXPORT extern const char kAboutScheme[];
CRURL_EXPORT extern const char16_t kAboutScheme16[];
CRURL_EXPORT extern const char kBlobScheme[];
CRURL_EXPORT extern const char16_t kBlobScheme16[];
// The content scheme is specific to Android for identifying a stored file.
CRURL_EXPORT extern const char kContentScheme[];
CRURL_EXPORT extern const char16_t kContentScheme16[];
CRURL_EXPORT extern const char kContentIDScheme[];
CRURL_EXPORT extern const char16_t kContentIDScheme16[];
CRURL_EXPORT extern const char kDataScheme[];
CRURL_EXPORT extern const char16_t kDataScheme16[];
CRURL_EXPORT extern const char kFileScheme[];
CRURL_EXPORT extern const char16_t kFileScheme16[];
CRURL_EXPORT extern const char kFileSystemScheme[];
CRURL_EXPORT extern const char16_t kFileSystemScheme16[];
CRURL_EXPORT extern const char kFtpScheme[];
CRURL_EXPORT extern const char16_t kFtpScheme16[];
CRURL_EXPORT extern const char kHttpScheme[];
CRURL_EXPORT extern const char16_t kHttpScheme16[];
CRURL_EXPORT extern const char kHttpsScheme[];
CRURL_EXPORT extern const char16_t kHttpsScheme16[];
CRURL_EXPORT extern const char kJavaScriptScheme[];
CRURL_EXPORT extern const char16_t kJavaScriptScheme16[];
CRURL_EXPORT extern const char kMailToScheme[];
CRURL_EXPORT extern const char16_t kMailToScheme16[];
CRURL_EXPORT extern const char kTelScheme[];
CRURL_EXPORT extern const char16_t kTelScheme16[];
CRURL_EXPORT extern const char kUrnScheme[];
CRURL_EXPORT extern const char16_t kUrnScheme16[];
CRURL_EXPORT extern const char kUuidInPackageScheme[];
CRURL_EXPORT extern const char16_t kUuidInPackageScheme16[];
CRURL_EXPORT extern const char kWebcalScheme[];
CRURL_EXPORT extern const char16_t kWebcalScheme16[];
CRURL_EXPORT extern const char kWsScheme[];
CRURL_EXPORT extern const char16_t kWsScheme16[];
CRURL_EXPORT extern const char kWssScheme[];
CRURL_EXPORT extern const char16_t kWssScheme16[];

// Used to separate a standard scheme and the hostname: "://".
CRURL_EXPORT extern const char kStandardSchemeSeparator[];
CRURL_EXPORT extern const char16_t kStandardSchemeSeparator16[];

CRURL_EXPORT extern const size_t kMaxURLChars;

}  // namespace url
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRURL_URL_CONSTANTS_H_