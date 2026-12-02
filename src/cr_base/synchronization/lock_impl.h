// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 61.0.3163.141

#ifndef MINI_CHROMIUM_SRC_CRBASE_SYNCHRONIZATION_LOCK_IMPL_H_
#define MINI_CHROMIUM_SRC_CRBASE_SYNCHRONIZATION_LOCK_IMPL_H_

#include "cr_base/base_export.h"
#include "cr_base/logging/logging.h"
#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_OS_WIN)
#include "cr_base/platform/win/windows_types.h"
#elif defined(MINI_CHROMIUM_OS_POSIX)
#include <errno.h>
#include <pthread.h>
#include <string.h>
#include <ostream>
#endif  // defined(MINI_CHROMIUM_OS_WIN)

namespace cr {

class Lock;
class ConditionVariable;
class WinVistaCondVar;

namespace internal {

// This class implements the underlying platform-specific spin-lock mechanism
// used for the Lock class. Do not use, use Lock instead.
class CRBASE_EXPORT LockImpl {
  friend class cr::Lock;
  friend class cr::ConditionVariable;
  friend class cr::WinVistaCondVar;

#if defined(MINI_CHROMIUM_OS_WIN)
  using NativeHandle = CR_CRITICAL_SECTION;
#elif defined(MINI_CHROMIUM_OS_POSIX)
  using NativeHandle = pthread_mutex_t;
#endif  // defined(MINI_CHROMIUM_OS_WIN)

  LockImpl();
  ~LockImpl();

  LockImpl(const LockImpl&) = delete;
  LockImpl& operator=(const LockImpl&) = delete;

  // If the lock is not held, take it and return true.  If the lock is already
  // held by something else, immediately return false.
  bool Try();

  // Take the lock, blocking until it is available if necessary.
  inline void Lock();

  // Release the lock.  This must only be called by the lock's holder: after
  // a successful call to Try, or a call to Lock.
  void Unlock();

  // Return the native underlying lock.
  // TODO(awalker): refactor lock and condition variables so that this is
  // unnecessary.
  NativeHandle* native_handle() { return &native_handle_; }

#if defined(MINI_CHROMIUM_OS_POSIX)
  // Whether this lock will attempt to use priority inheritance.
  static bool PriorityInheritanceAvailable();
#endif  // defined(MINI_CHROMIUM_OS_POSIX)

  void LockInternalWithTracking();
  NativeHandle native_handle_;
};

void LockImpl::Lock() {
  // The ScopedLockAcquireActivity in LockInternalWithTracking() (not inlined
  // here because of circular includes) is relatively expensive and so its
  // actions can become significant due to the very large number of locks that
  // tend to be used throughout the build. It is also not needed unless the lock
  // is contended.
  //
  // To avoid this cost in the vast majority of the calls, simply "try" the lock
  // first and only do the (tracked) blocking call if that fails. |Try()| is
  // cheap on platforms with futex-type locks, as it doesn't call into the
  // kernel.
  if (CR_LIKELY(Try()))
    return;

  LockInternalWithTracking();
}

// This is an implementation used for AutoLock templated on the lock type.
template <class LockType>
class BasicAutoLock {
 public:
  struct AlreadyAcquired {};

  BasicAutoLock(const BasicAutoLock&) = delete;
  BasicAutoLock& operator=(const BasicAutoLock&) = delete;

  explicit BasicAutoLock(LockType& lock)
      : lock_(lock) {
    lock_.Acquire();
  }

  BasicAutoLock(LockType& lock, const AlreadyAcquired&)
      : lock_(lock) {
    lock_.AssertAcquired();
  }

  ~BasicAutoLock() {
    lock_.AssertAcquired();
    lock_.Release();
  }

 private:
  LockType& lock_;
};

// This is an implementation used for AutoUnlock templated on the lock type.
template <class LockType>
class BasicAutoUnlock {
 public:
  BasicAutoUnlock(const BasicAutoUnlock&) = delete;
  BasicAutoUnlock& operator=(const BasicAutoUnlock&) = delete;

  explicit BasicAutoUnlock(LockType& lock) : lock_(lock) {
    // We require our caller to have the lock.
    lock_.AssertAcquired();
    lock_.Release();
  }

  ~BasicAutoUnlock() { lock_.Acquire(); }

 private:
  LockType& lock_;
};

// This is an implementation used for AutoLockMaybe templated on the lock type.
template <class LockType>
class BasicAutoLockMaybe {
 public:
  BasicAutoLockMaybe(const BasicAutoLockMaybe&) = delete;
  BasicAutoLockMaybe& operator=(const BasicAutoLockMaybe&) = delete;

  explicit BasicAutoLockMaybe(LockType* lock)
      : lock_(lock) {
    if (lock_)
      lock_->Acquire();
  }

  ~BasicAutoLockMaybe() {
    if (lock_) {
      lock_->AssertAcquired();
      lock_->Release();
    }
  }

 private:
  LockType* const lock_;
};

// This is an implementation used for ReleasableAutoLock templated on the lock
// type.
template <class LockType>
class BasicReleasableAutoLock {
 public:
  BasicReleasableAutoLock(const BasicReleasableAutoLock&) = delete;
  BasicReleasableAutoLock& operator=(const BasicReleasableAutoLock&) = delete;

  explicit BasicReleasableAutoLock(LockType* lock)
      : lock_(lock) {
    CR_DCHECK(lock_);
    lock_->Acquire();
  }

  ~BasicReleasableAutoLock() {
    if (lock_) {
      lock_->AssertAcquired();
      lock_->Release();
    }
  }

  void Release() {
    CR_DCHECK(lock_);
    lock_->AssertAcquired();
    lock_->Release();
    lock_ = nullptr;
  }

 private:
  LockType* lock_;
};

}  // namespace internal
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_SYNCHRONIZATION_LOCK_IMPL_H_