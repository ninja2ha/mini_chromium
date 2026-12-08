// Copyright 2025 Ninja2ha. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_base/platform/win/win_util.h"

typedef struct IUnknown IUnknown;  // fixs bugs in vs2017_xp
#include <windows.h>

#include "cr_base/memory/no_destructor.h"
#include "cr_base/memory/ptr_util.h"

namespace cr {
namespace win {

HMODULE CurrentModule() {
  static cr::NoDestructor<HMODULE> cur_mod([] {
    MEMORY_BASIC_INFORMATION mbi;
    ExplicitZeroMemory(&mbi, sizeof(mbi));
    VirtualQuery(CurrentModule, &mbi, sizeof(mbi));
    return reinterpret_cast<HMODULE>(mbi.AllocationBase);
  }());
  return *cur_mod;
}

HMODULE GetNtDllModule() {
  static cr::NoDestructor<HMODULE> ntdll([] {
    return GetModuleHandleW(L"ntdll.dll");
  }());
  return *ntdll;
}

HMODULE GetKernel32Module() {
  static cr::NoDestructor<HMODULE> kernel32([]{
    return GetModuleHandleW(L"kernel32.dll");
  }());
  return *kernel32;
}

HMODULE GetKernelBaseModule() {
  static cr::NoDestructor<HMODULE> kernelbase([] {
    return GetModuleHandleW(L"kernelbase.dll");
  }());
  return *kernelbase;
}

} // namespace win
} // namespace cr
