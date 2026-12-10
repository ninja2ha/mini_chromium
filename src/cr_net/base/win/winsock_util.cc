// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_net/base/win/winsock_util.h"

#include "cr_base/logging/logging.h"
#include "cr_base/compiler_platform.h"

#include "cr_net/base/sys_addrinfo.h"

namespace cr {
namespace net {

namespace {

// Prevent the compiler from optimizing away the arguments so they appear
// nicely on the stack in crash dumps.
///CR_MSVC_PUSH_DISABLE_WARNING(4748);
///CR_MSVC_DISABLE_OPTIMIZE();

// Pass the important values as function arguments so that they are available
// in crash dumps.
void CheckEventWait(WSAEVENT hEvent, DWORD wait_rv, DWORD expected) {
  if (wait_rv != expected) {
    DWORD err = ERROR_SUCCESS;
    if (wait_rv == WAIT_FAILED)
      err = GetLastError();
    CR_CHECK(false);  // Crash.
  }
}

///CR_MSVC_ENABLE_OPTIMIZE();
///CR_MSVC_POP_WARNING(pop);

}  // namespace

void AssertEventNotSignaled(HANDLE hEvent) {
  DWORD wait_rv = WaitForSingleObject(hEvent, 0);
  CheckEventWait(hEvent, wait_rv, WAIT_TIMEOUT);
}

bool ResetEventIfSignaled(HANDLE hEvent) {
  // TODO(wtc): Remove the CHECKs after enough testing.
  DWORD wait_rv = WaitForSingleObject(hEvent, 0);
  if (wait_rv == WAIT_TIMEOUT)
    return false;  // The event object is not signaled.
  CheckEventWait(hEvent, wait_rv, WAIT_OBJECT_0);
  BOOL ok = WSAResetEvent(hEvent);
  CR_CHECK(ok);
  return true;
}

}  // namespace net
}  // cr
