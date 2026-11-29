// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_wincore/hook.h"

#include "cr_base/logging/logging.h"
#include "cr_base/memory/no_destructor.h"

#include "cr_wincore/third_party/minhook/src/minhook.h"

namespace cr {
namespace win {

// static
Hooker* Hooker::GetInstance() {
  return Singleton<Hooker>::get();
}

Hooker::Hooker() {
  MH_STATUS status = ::MH_Initialize();

  CR_DLOG_IF(Error, status != MH_OK) 
      << "Failed to initialize minhook, error:" << status;
}

Hooker::~Hooker() {
  MH_STATUS status = MH_Uninitialize();

  CR_DLOG_IF(Error, status != MH_OK) 
      << "Failed to uninitialize minhook, error:" << status;
}

bool Hooker::CreateHook(void* target, 
                        void* detour, 
                        void** original, 
                        bool enable) {
  MH_STATUS status = MH_CreateHook(target, detour, original);
  CR_DLOG_IF(Error, status != MH_OK) 
      << "Failed to create the hook, error:" << status;

  if (enable && status == MH_OK) 
    return this->EnableHook(target);
  return status == MH_OK;
}

bool Hooker::CreateContextHook(void* target, 
                               ContextCallback callback, 
                               bool enable) {
#if defined(MINI_CHROMIUM_ARCH_CPU_X86)
  static_assert(offsetof(ContextRegister, esp) == 7 * 4, 
                "dont motify the structure!");

  unsigned char shell_code[] = {
    0x54,       // push esp - 0x00
    0x55,       // push ebp - 0x01
    0x56,       // push esi - 0x02
    0x57,       // push edi - 0x03
    0x52,       // push edx - 0x04
    0x51,       // push ecx - 0x05
    0x53,       // push ebx - 0x06
    0x50,       // push eax - 0x07
    0x8B, 0xC4, // mov eax, esp  - 0x08
    0x50,       // push eax - 0x0A
    0xB8, 0x00, 0x00, 0x00, 0x00, // mov eax, ... // 0x0B
    0xFF, 0xD0, // call eax - 0x10
    0x58,       // pop eax  - 0x12
    0x58,       // pop eax  - 0x13
    0x5B,       // pop ebx  - 0x14
    0x59,       // pop ecx  - 0x15
    0x5A,       // pop edx  - 0x16
    0x5F,       // pop edi  - 0x17
    0x5E,       // pop esi  - 0x18
    0x5D,       // pop ebp  - 0x19
    0x5C        // pop esp  - 0x1A
  }; 

  *(uintptr_t*)(shell_code + 0x0B + 0x1) = (uintptr_t)callback;
#elif defined(MINI_CHROMIUM_ARCH_CPU_X86_64)
  static_assert(offsetof(ContextRegister, rsp) == 15 * 8, 
                "Warning!!! Do dont motify the structure.");

  unsigned char shell_code[] = {
    0x54,       // push rsp - 0x00
    0x55,       // push rbp - 0x01
    0x56,       // push rsi - 0x02
    0x57,       // push rdi - 0x03
    0x52,       // push rdx - 0x04
    0x51,       // push rcx - 0x05
    0x53,       // push rbx - 0x06
    0x50,       // push rax - 0x07
    0x41, 0x57, // push r15 - 0x08
    0x41, 0x56, // push r14 - 0x0A
    0x41, 0x55, // push r13 - 0x0C
    0x41, 0x54, // push r12 - 0x0E
    0x41, 0x53, // push r11 - 0x10
    0x41, 0x52, // push r10 - 0x12
    0x41, 0x51, // push r9  - 0x14
    0x41, 0x50, // push r8  - 0x16
    0x48, 0x8B, 0xC4, // mov rax, rsp - 0x18
    0x50,       // push rax - 0x1B
    0x48, 0xB8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // mov eax, ... // 0x1C
    0xFF, 0xD0, // call eax - 0x26
    0x41, 0x58, // pop r8   - 0x28
    0x41, 0x59, // pop r9   - 0x2A
    0x41, 0x5A, // pop r10  - 0x2C
    0x41, 0x5B, // pop r11  - 0x2E
    0x41, 0x5C, // pop r12  - 0x30
    0x41, 0x5D, // pop r13  - 0x32
    0x41, 0x5E, // pop r14  - 0x34
    0x41, 0x5F, // pop r15  - 0x36
    0x58,       // pop eax  - 0x38
    0x5B,       // pop ebx  - 0x39 
    0x59,       // pop ecx  - 0x3A
    0x5A,       // pop edx  - 0x3B
    0x5F,       // pop edi  - 0x3C
    0x5E,       // pop esi  - 0x3D
    0x5D,       // pop ebp  - 0x3E
    0x5C        // pop esp  - 0x3F
  };

  *(uintptr_t*)(shell_code + 0x1C + 0x2) = (uintptr_t)callback;
#endif
  MH_STATUS status = 
      ::MH_CreateHookWithShell(target, NULL, shell_code, sizeof(shell_code));
  CR_DLOG_IF(Error, status != MH_OK) 
      << "Failed to create the context hook, error:" << status;

  if (enable && status == MH_OK) 
    return this->EnableHook(target);
  return status == MH_OK;
}

bool Hooker::EnableHook(void* target) {
  MH_STATUS status = ::MH_EnableHook(target);
  CR_DLOG_IF(Error, status != MH_OK) 
      << "Failed to enable the hook, error:" << status;
  return status == MH_OK;
}

bool Hooker::EnableAllHook() {
  MH_STATUS status = ::MH_EnableHook(MH_ALL_HOOKS);
  CR_DLOG_IF(Error, status != MH_OK) 
      << "Failed to enable all hooks, error:" << status;
  return status == MH_OK;
}

bool Hooker::DisableHook(void* target) {
  MH_STATUS status = ::MH_DisableHook(target);
  CR_DLOG_IF(Error, status != MH_OK) 
      << "Failed to disable the hook, error:" << status;
  return status == MH_OK;
}

bool Hooker::DisableAllHook() {
  MH_STATUS status = ::MH_DisableHook(MH_ALL_HOOKS);
  CR_DLOG_IF(Error, status != MH_OK) 
      << "Failed to disable all hooks, error:" << status;
  return status == MH_OK;
}

////////////////////////////////////////////////////////////////////////////////

namespace {

cr::ThreadLocalBoolean* GetAvoidRecursionTls() {
  static cr::NoDestructor<cr::ThreadLocalBoolean> tls;
  return tls.get();
}

}  // namespace

Hooker::ScopedAvoidRecursionFlag::ScopedAvoidRecursionFlag() {
  flag_ = GetAvoidRecursionTls()->Get();
  if (!flag_) {
    GetAvoidRecursionTls()->Set(true);
  }
}

Hooker::ScopedAvoidRecursionFlag::~ScopedAvoidRecursionFlag() {
  if (!flag_) {
    GetAvoidRecursionTls()->Set(false);
  }
}

}  // namespace win   
}  // namespace cr