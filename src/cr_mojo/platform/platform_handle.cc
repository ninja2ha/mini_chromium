// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_mojo/platform/platform_handle.h"

#include "cr_base/logging/logging.h"
#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_OS_WIN)
#include "cr_base/platform/win/scoped_handle.h"
#include "cr_base/platform/win/windows_full.h"
#elif defined(MINI_CHROMIUM_OS_MAC)
#include <mach/mach_vm.h>

#include "cr_base/logging/apple/logging_apple.h"
#include "cr_base/platform/apple/scoped_mach_port.h"
#endif

#if defined(MINI_CHROMIUM_OS_POSIX)
#include <unistd.h>

#include "cr_base/files/scoped_file.h"
#endif

namespace cr {
namespace mojo {

namespace {

#if defined(MINI_CHROMIUM_OS_WIN)
cr::win::ScopedHandle CloneHandle(const cr::win::ScopedHandle& handle) {
  CR_DCHECK(handle.IsValid());

  HANDLE dupe;
  BOOL result = ::DuplicateHandle(::GetCurrentProcess(), handle.Get(),
                                  ::GetCurrentProcess(), &dupe, 0, FALSE,
                                  DUPLICATE_SAME_ACCESS);
  if (!result)
    return cr::win::ScopedHandle();
  CR_DCHECK(dupe != INVALID_HANDLE_VALUE);
  return cr::win::ScopedHandle(dupe);
}
#elif defined(MINI_CHROMIUM_OS_MAC)
cr::apple::ScopedMachSendRight CloneMachPort(
    const cr::apple::ScopedMachSendRight& mach_port) {
  CR_DCHECK(mach_port.is_valid());

  kern_return_t kr = mach_port_mod_refs(mach_task_self(), mach_port.get(),
                                        MACH_PORT_RIGHT_SEND, 1);
  if (kr != KERN_SUCCESS) {
    CR_MACH_DLOG(ERROR, kr) << "mach_port_mod_refs";
    return cr::apple::ScopedMachSendRight();
  }
  return cr::apple::ScopedMachSendRight(mach_port.get());
}
#endif

#if defined(MINI_CHROMIUM_OS_POSIX)
cr::ScopedFD CloneFD(const cr::ScopedFD& fd) {
  CR_DCHECK(fd.is_valid());
  return cr::ScopedFD(dup(fd.get()));
}
#endif

}  // namespace

PlatformHandle::PlatformHandle() = default;

PlatformHandle::PlatformHandle(PlatformHandle&& other) {
  *this = std::move(other);
}

#if defined(MINI_CHROMIUM_OS_WIN)
PlatformHandle::PlatformHandle(cr::win::ScopedHandle handle)
    : type_(Type::kHandle), handle_(std::move(handle)) {}
#elif defined(MINI_CHROMIUM_OS_MAC)
PlatformHandle::PlatformHandle(cr::apple::ScopedMachSendRight mach_port)
    : type_(Type::kMachSend), mach_send_(std::move(mach_port)) {}
PlatformHandle::PlatformHandle(cr::apple::ScopedMachReceiveRight mach_port)
    : type_(Type::kMachReceive), mach_receive_(std::move(mach_port)) {}
#endif

#if defined(MINI_CHROMIUM_OS_POSIX)
PlatformHandle::PlatformHandle(cr::ScopedFD fd)
    : type_(Type::kFd), fd_(std::move(fd)) {
}
#endif

PlatformHandle::~PlatformHandle() = default;

PlatformHandle& PlatformHandle::operator=(PlatformHandle&& other) {
  type_ = other.type_;
  other.type_ = Type::kNone;

#if defined(MINI_CHROMIUM_OS_WIN)
  handle_ = std::move(other.handle_);
#elif defined(MINI_CHROMIUM_OS_MAC)
  mach_send_ = std::move(other.mach_send_);
  mach_receive_ = std::move(other.mach_receive_);
#endif

#if defined(MINI_CHROMIUM_OS_POSIX)
  fd_ = std::move(other.fd_);
#endif

  return *this;
}

void PlatformHandle::reset() {
  type_ = Type::kNone;

#if defined(MINI_CHROMIUM_OS_WIN)
  handle_.Close();
#elif defined(MINI_CHROMIUM_OS_MAC)
  mach_send_.reset();
  mach_receive_.reset();
#endif

#if defined(MINI_CHROMIUM_OS_POSIX)
  fd_.reset();
#endif
}

void PlatformHandle::release() {
  type_ = Type::kNone;

#if defined(MINI_CHROMIUM_OS_WIN)
  cr::ignore_result(handle_.Take());
#elif defined(MINI_CHROMIUM_OS_MAC)
  cr::ignore_result(mach_send_.release());
  cr::ignore_result(mach_receive_.release());
#endif

#if defined(MINI_CHROMIUM_OS_POSIX)
  cr::ignore_result(fd_.release());
#endif
}

PlatformHandle PlatformHandle::Clone() const {
#if defined(MINI_CHROMIUM_OS_WIN)
  return PlatformHandle(CloneHandle(handle_));
#elif defined(MINI_CHROMIUM_OS_MAC)
  if (is_valid_mach_send())
    return PlatformHandle(CloneMachPort(mach_send_));
  CR_CHECK(!is_valid_mach_receive()) << "Cannot clone Mach receive rights";
  return PlatformHandle(CloneFD(fd_));
#elif defined(MINI_CHROMIUM_OS_POSIX)
  return PlatformHandle(CloneFD(fd_));
#endif
}

}  // namespace mojo
}  // namespace cr
