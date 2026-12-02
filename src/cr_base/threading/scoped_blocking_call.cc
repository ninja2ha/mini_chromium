// Copyright 2017 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_base/threading/scoped_blocking_call.h"

#include "cr_base/memory/no_destructor.h"
#include "cr_base/util/scoped_clear_last_error.h"
#include "cr_base/threading/thread_local.h"
#include "cr_base/threading/thread_restrictions.h"
///#include "cr_base/trace_event/trace_event.h"
#include "cr_base/compiler_platform.h"

namespace cr {

namespace {

ThreadLocalPointer<internal::BlockingObserver>* tls_blocking_observer() {
  static cr::NoDestructor<
             ThreadLocalPointer<internal::BlockingObserver>> tls;
  return tls.get();
}

// Last ScopedBlockingCall instantiated on this thread.
ThreadLocalPointer<internal::UncheckedScopedBlockingCall>* 
tls_last_scoped_blocking_call() {
  static cr::NoDestructor<
             ThreadLocalPointer<internal::UncheckedScopedBlockingCall>> tls;
  return tls.get();
}


#if CR_DCHECK_IS_ON()
// Used to verify that the trace events used in the constructor do not result in
// instantiating a ScopedBlockingCall themselves (which would cause an infinite
// reentrancy loop).
ThreadLocalBoolean* tls_construction_in_progress() {
  static cr::NoDestructor<ThreadLocalBoolean> tls;
  return tls.get();
}

#endif

}  // namespace

namespace internal {

UncheckedScopedBlockingCall::UncheckedScopedBlockingCall(
    BlockingType blocking_type)
    : blocking_observer_(tls_blocking_observer()->Get()),
      previous_scoped_blocking_call_(tls_last_scoped_blocking_call()->Get()),
      is_will_block_(blocking_type == BlockingType::WILL_BLOCK ||
                     (previous_scoped_blocking_call_ &&
                      previous_scoped_blocking_call_->is_will_block_)) {
  tls_last_scoped_blocking_call()->Set(this);

  if (blocking_observer_) {
    if (!previous_scoped_blocking_call_) {
      blocking_observer_->BlockingStarted(blocking_type);
    } else if (blocking_type == BlockingType::WILL_BLOCK &&
               !previous_scoped_blocking_call_->is_will_block_) {
      blocking_observer_->BlockingTypeUpgraded();
    }
  }
}

UncheckedScopedBlockingCall::~UncheckedScopedBlockingCall() {
  // TLS affects result of GetLastError() on Windows. ScopedClearLastError
  // prevents side effect.
  cr::ScopedClearLastError save_last_error;
  CR_DCHECK(this == tls_last_scoped_blocking_call()->Get());
  tls_last_scoped_blocking_call()->Set(previous_scoped_blocking_call_);
  if (blocking_observer_ && !previous_scoped_blocking_call_)
    blocking_observer_->BlockingEnded();
}

}  // namespace internal

ScopedBlockingCall::ScopedBlockingCall(const Location& from_here,
                                       BlockingType blocking_type)
    : UncheckedScopedBlockingCall(blocking_type) {
#if CR_DCHECK_IS_ON()
  CR_DCHECK(!tls_construction_in_progress()->Get());
  tls_construction_in_progress()->Set(true);
#endif

  internal::AssertBlockingAllowed();
  ///TRACE_EVENT_BEGIN2("base", "ScopedBlockingCall", "file_name",
  ///                   from_here.file_name(), "function_name",
  ///                   from_here.function_name());
#if CR_DCHECK_IS_ON()
  tls_construction_in_progress()->Set(false);
#endif
}

ScopedBlockingCall::~ScopedBlockingCall() {
  ///TRACE_EVENT_END0("base", "ScopedBlockingCall");
}

namespace internal {

ScopedBlockingCallWithBaseSyncPrimitives::
    ScopedBlockingCallWithBaseSyncPrimitives(const Location& from_here,
                                             BlockingType blocking_type)
    : UncheckedScopedBlockingCall(blocking_type) {
#if CR_DCHECK_IS_ON()
  CR_DCHECK(!tls_construction_in_progress()->Get());
  tls_construction_in_progress()->Set(true);
#endif

  internal::AssertBaseSyncPrimitivesAllowed();
  ///TRACE_EVENT_BEGIN2("base", "ScopedBlockingCallWithBaseSyncPrimitives",
  ///                   "file_name", from_here.file_name(), "function_name",
  ///                   from_here.function_name());

#if CR_DCHECK_IS_ON()
  tls_construction_in_progress()->Set(false);
#endif
}

ScopedBlockingCallWithBaseSyncPrimitives::
    ~ScopedBlockingCallWithBaseSyncPrimitives() {
  ///TRACE_EVENT_END0("base", "ScopedBlockingCallWithBaseSyncPrimitives");
}

void SetBlockingObserverForCurrentThread(BlockingObserver* blocking_observer) {
  CR_DCHECK(!tls_blocking_observer()->Get());
  tls_blocking_observer()->Set(blocking_observer);
}

void ClearBlockingObserverForCurrentThread() {
  tls_blocking_observer()->Set(nullptr);
}

ScopedClearBlockingObserverForTesting::ScopedClearBlockingObserverForTesting()
    : blocking_observer_(tls_blocking_observer()->Get()) {
  tls_blocking_observer()->Set(nullptr);
}

ScopedClearBlockingObserverForTesting::
    ~ScopedClearBlockingObserverForTesting() {
  CR_DCHECK(!tls_blocking_observer()->Get());
  tls_blocking_observer()->Set(blocking_observer_);
}

}  // namespace internal

}  // namespace cr