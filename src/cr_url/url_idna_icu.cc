// Copyright 2016 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string.h>

#include <string>

#include "cr_base/logging/logging.h"
#include "cr_base/strings/string_piece.h"
#include "cr_base/strings/string_util.h"

#include "cr_url/url_canon_internal.h"

namespace cr {
namespace url {

// Only allow ASCII to avoid ICU dependency. 
bool IDNToASCII(cr::StringPiece16 src, CanonOutputW* output) {
  if (cr::IsStringASCII(src)) {
    output->Append(src.data(), src.size());
    return true;
  }
  CR_DCHECK(false) << "IDN URL support is not available.";
  return false;
}

}  // namespace url
}  // namespace cr