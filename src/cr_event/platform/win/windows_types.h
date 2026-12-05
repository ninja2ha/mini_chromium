// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CREVENT_PLATFORM_WIN_WINDOWS_TYPES_H_
#define MINI_CHROMIUM_SRC_CREVENT_PLATFORM_WIN_WINDOWS_TYPES_H_

#include "cr_base/platform/win/windows_types.h"

#if defined(__cplusplus)
extern "C" {
#endif

#define MAKEINTATOMW(i)  (LPWSTR)((ULONG_PTR)((WORD)(i)))

typedef UINT_PTR WPARAM;
typedef LONG_PTR LPARAM;
typedef LONG_PTR LRESULT;
typedef long HRESULT;

// Forward declare Windows compatible handles.
#define CHROME_DECLARE_HANDLE(name) \
  struct name##__;                  \
  typedef struct name##__* name
CHROME_DECLARE_HANDLE(HWND);
CHROME_DECLARE_HANDLE(HICON);
#undef CHROME_DECLARE_HANDLE

typedef HICON HCURSOR;
typedef struct tagMSG MSG, *PMSG, *NPMSG, *LPMSG;

// Copied from windows.h
struct CR_OVERLAPPED {
  ULONG_PTR Internal;
  ULONG_PTR InternalHigh;
  union {
    struct {
      DWORD Offset;
      DWORD OffsetHigh;
    };
    PVOID Pointer;
  };
  HANDLE  hEvent;
};
typedef struct _OVERLAPPED OVERLAPPED;

#if defined(__cplusplus)
}
#endif

namespace cr {
namespace win {


inline OVERLAPPED* ToNativeType(CR_OVERLAPPED* ptr) {
  return reinterpret_cast<OVERLAPPED*>(ptr);
}

}  // namespace win
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CREVENT_PLATFORM_WIN_WINDOWS_TYPES _H_