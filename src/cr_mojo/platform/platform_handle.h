// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRMOJO_PLATFORM_PLATFORM_HANDLE_H_
#define MINI_CHROMIUM_SRC_CRMOJO_PLATFORM_PLATFORM_HANDLE_H_

#include "cr_base/logging/logging.h"
#include "cr_base/files/platform_file.h"
#include "cr_base/compiler_platform.h"

#include "cr_mojo/mojo_export.h"

#if defined(MINI_CHROMIUM_OS_WIN)
#include "cr_base/platform/win/scoped_handle.h"
#elif defined(MINI_CHROMIUM_OS_MAC)
#include "cr_base/platform/apple/scoped_mach_port.h"
#endif

#if defined(MINI_CHROMIUM_OS_POSIX)
#include "cr_base/files/scoped_file.h"
#endif

namespace cr {
namespace mojo {

// A PlatformHandle is a generic wrapper around a platform-specific system
// handle type, e.g. a POSIX file descriptor, Windows HANDLE, or macOS Mach
// port. This can wrap any of various such types depending on the host platform
// for which it's compiled.
//
// This is useful primarily for two reasons:
//
// - Interacting with the Mojo invitation API, which use OS primitives to
//   bootstrap Mojo IPC connections.
// - Interacting with Mojo platform handle wrapping and unwrapping API, which
//   allows handles to OS primitives to be transmitted over Mojo IPC with a
//   stable wire representation via Mojo handles.
//
// NOTE: This assumes ownership if the handle it represents.
class CRMOJO_EXPORT PlatformHandle {
 public:
  enum class Type {
    kNone,
#if defined(MINI_CHROMIUM_OS_WIN)
    kHandle,
#elif defined(MINI_CHROMIUM_OS_MAC)
    kMachSend,
    kMachReceive,
#endif
#if defined(MINI_CHROMIUM_OS_POSIX)
    kFd,
#endif
  };

  PlatformHandle(const PlatformHandle&) = delete;
  PlatformHandle& operator=(const PlatformHandle&) = delete;
  PlatformHandle();
  PlatformHandle(PlatformHandle&& other);

#if defined(MINI_CHROMIUM_OS_WIN)
  explicit PlatformHandle(cr::win::ScopedHandle handle);
#elif defined(MINI_CHROMIUM_OS_MAC)
  explicit PlatformHandle(cr::apple::ScopedMachSendRight mach_port);
  explicit PlatformHandle(cr::apple::ScopedMachReceiveRight mach_port);
#endif

#if defined(MINI_CHROMIUM_OS_POSIX)
  explicit PlatformHandle(cr::ScopedFD fd);
#endif

  ~PlatformHandle();

  PlatformHandle& operator=(PlatformHandle&& other);

  Type type() const { return type_; }

  void reset();

  // Relinquishes ownership of the underlying handle, regardless of type, and
  // discards its value. To release and obtain the underlying handle value, use
  // one of the specific |Release*()| methods below.
  void release();

  // Duplicates the underlying platform handle, returning a new PlatformHandle
  // which owns it.
  PlatformHandle Clone() const;

#if defined(MINI_CHROMIUM_OS_WIN)
  bool is_valid() const { return is_valid_handle(); }
  bool is_valid_handle() const { return handle_.IsValid(); }
  bool is_handle() const { return type_ == Type::kHandle; }
  const cr::win::ScopedHandle& GetHandle() const { return handle_; }
  cr::win::ScopedHandle TakeHandle() {
    CR_DCHECK(type_ == Type::kHandle);
    type_ = Type::kNone;
    return std::move(handle_);
  }
  HANDLE ReleaseHandle() CR_WARN_UNUSED_RESULT {
    CR_DCHECK(type_ == Type::kHandle);
    type_ = Type::kNone;
    return handle_.Take();
  }
#elif defined(MINI_CHROMIUM_OS_MAC)
  bool is_valid() const { return is_valid_fd() || is_valid_mach_port(); }
  bool is_valid_mach_port() const {
    return is_valid_mach_send() || is_valid_mach_receive();
  }

  bool is_valid_mach_send() const { return mach_send_.is_valid(); }
  bool is_mach_send() const { return type_ == Type::kMachSend; }
  const cr::apple::ScopedMachSendRight& GetMachSendRight() const {
    return mach_send_;
  }
  cr::apple::ScopedMachSendRight TakeMachSendRight() {
    if (type_ == Type::kMachSend)
      type_ = Type::kNone;
    return std::move(mach_send_);
  }
  mach_port_t ReleaseMachSendRight() CR_WARN_UNUSED_RESULT {
    return TakeMachSendRight().release();
  }

  bool is_valid_mach_receive() const { return mach_receive_.is_valid(); }
  bool is_mach_receive() const { return type_ == Type::kMachReceive; }
  const cr::apple::ScopedMachReceiveRight& GetMachReceiveRight() const {
    return mach_receive_;
  }
  cr::apple::ScopedMachReceiveRight TakeMachReceiveRight() {
    if (type_ == Type::kMachReceive)
      type_ = Type::kNone;
    return std::move(mach_receive_);
  }
  mach_port_t ReleaseMachReceiveRight() CR_WARN_UNUSED_RESULT {
    return TakeMachReceiveRight().release();
  }
#elif defined(MINI_CHROMIUM_OS_POSIX)
  bool is_valid() const { return is_valid_fd(); }
#else
#error "Unsupported platform."
#endif

#if defined(MINI_CHROMIUM_OS_POSIX)
  bool is_valid_fd() const { return fd_.is_valid(); }
  bool is_fd() const { return type_ == Type::kFd; }
  const cr::ScopedFD& GetFD() const { return fd_; }
  cr::ScopedFD TakeFD() {
    if (type_ == Type::kFd)
      type_ = Type::kNone;
    return std::move(fd_);
  }
  int ReleaseFD() CR_WARN_UNUSED_RESULT {
    if (type_ == Type::kFd)
      type_ = Type::kNone;
    return fd_.release();
  }
#endif

  bool is_valid_platform_file() const {
#if defined(MINI_CHROMIUM_OS_POSIX)
    return is_valid_fd();
#elif defined(MINI_CHROMIUM_OS_WIN)
    return is_valid_handle();
#else
#error "Unsupported platform"
#endif
  }
  cr::ScopedPlatformFile TakePlatformFile() {
#if defined(MINI_CHROMIUM_OS_POSIX)
    return TakeFD();
#elif defined(MINI_CHROMIUM_OS_WIN)
    return TakeHandle();
#else
#error "Unsupported platform"
#endif
  }
  cr::PlatformFile ReleasePlatformFile() CR_WARN_UNUSED_RESULT {
#if defined(MINI_CHROMIUM_OS_POSIX)
    return ReleaseFD();
#elif defined(MINI_CHROMIUM_OS_WIN)
    return ReleaseHandle();
#else
#error "Unsupported platform"
#endif
  }

 private:
  Type type_ = Type::kNone;

#if defined(MINI_CHROMIUM_OS_WIN)
  cr::win::ScopedHandle handle_;
#elif defined(MINI_CHROMIUM_OS_MAC)
  cr::apple::ScopedMachSendRight mach_send_;
  cr::apple::ScopedMachReceiveRight mach_receive_;
#endif

#if defined(MINI_CHROMIUM_OS_POSIX)
  cr::ScopedFD fd_;
#endif
};

}  // namespace mojo
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRMOJO_PLATFORM_PLATFORM_HANDLE_H_
