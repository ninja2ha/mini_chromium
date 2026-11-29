// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 81.0.4044.156

#include "cr_base/threading/thread_restrictions.h"

#if CR_DCHECK_IS_ON()

#include "cr_base/logging/logging.h"
#include "cr_base/memory/no_destructor.h"
#include "cr_base/threading/thread_local.h"
#include "cr_base/compiler_platform.h"

namespace cr {

std::ostream& operator<<(std::ostream&out, const ThreadLocalBoolean& tl) {
  out << "currently set to " << (tl.Get() ? "true" : "false");
  return out;
}

namespace {

ThreadLocalBoolean* g_blocking_disallowed() {
  static cr::NoDestructor<ThreadLocalBoolean> tls;
  return tls.get();
}

ThreadLocalBoolean* g_singleton_disallowed() {
  static cr::NoDestructor<ThreadLocalBoolean> tls;
  return tls.get();
}

ThreadLocalBoolean* g_base_sync_primitives_disallowed() {
  static cr::NoDestructor<ThreadLocalBoolean> tls;
  return tls.get();
}

ThreadLocalBoolean* g_cpu_intensive_work_disallowed() {
  static cr::NoDestructor<ThreadLocalBoolean> tls;
  return tls.get();
}

}  // namespace

namespace internal {

void AssertBlockingAllowed() {
  CR_DCHECK(!g_blocking_disallowed()->Get())
      << "Function marked as blocking was called from a scope that disallows "
         "blocking! If this task is running inside the ThreadPool, it needs "
         "to have MayBlock() in its TaskTraits. Otherwise, consider making "
         "this blocking work asynchronous or, as a last resort, you may use "
         "ScopedAllowBlocking (see its documentation for best practices).\n"
      << "g_blocking_disallowed " << g_blocking_disallowed();
}

}  // namespace internal

void DisallowBlocking() {
  g_blocking_disallowed()->Set(true);
}

ScopedDisallowBlocking::ScopedDisallowBlocking()
    : was_disallowed_(g_blocking_disallowed()->Get()) {
  g_blocking_disallowed()->Set(true);
}

ScopedDisallowBlocking::~ScopedDisallowBlocking() {
  CR_DCHECK(g_blocking_disallowed()->Get());
  g_blocking_disallowed()->Set(was_disallowed_);
}

ScopedAllowBlocking::ScopedAllowBlocking()
    : was_disallowed_(g_blocking_disallowed()->Get()) {
  g_blocking_disallowed()->Set(false);
}

ScopedAllowBlocking::~ScopedAllowBlocking() {
  CR_DCHECK(!g_blocking_disallowed()->Get());
  g_blocking_disallowed()->Set(was_disallowed_);
}

void DisallowBaseSyncPrimitives() {
  g_base_sync_primitives_disallowed()->Set(true);
}

ScopedAllowBaseSyncPrimitives::ScopedAllowBaseSyncPrimitives()
    : was_disallowed_(g_base_sync_primitives_disallowed()->Get()) {
  CR_DCHECK(!g_blocking_disallowed()->Get())
      << "To allow //base sync primitives in a scope where blocking is "
         "disallowed use ScopedAllowBaseSyncPrimitivesOutsideBlockingScope.\n"
      << "g_blocking_disallowed " << g_blocking_disallowed();
  g_base_sync_primitives_disallowed()->Set(false);
}

ScopedAllowBaseSyncPrimitives::~ScopedAllowBaseSyncPrimitives() {
  CR_DCHECK(!g_base_sync_primitives_disallowed()->Get());
  g_base_sync_primitives_disallowed()->Set(was_disallowed_);
}

ScopedAllowBaseSyncPrimitivesOutsideBlockingScope::
    ScopedAllowBaseSyncPrimitivesOutsideBlockingScope()
    : was_disallowed_(g_base_sync_primitives_disallowed()->Get()) {
  g_base_sync_primitives_disallowed()->Set(false);
}

ScopedAllowBaseSyncPrimitivesOutsideBlockingScope::
    ~ScopedAllowBaseSyncPrimitivesOutsideBlockingScope() {
  CR_DCHECK(!g_base_sync_primitives_disallowed()->Get());
  g_base_sync_primitives_disallowed()->Set(was_disallowed_);
}

namespace internal {

void AssertBaseSyncPrimitivesAllowed() {
  CR_DCHECK(!g_base_sync_primitives_disallowed()->Get())
      << "Waiting on a //base sync primitive is not allowed on this thread to "
         "prevent jank and deadlock. If waiting on a //base sync primitive is "
         "unavoidable, do it within the scope of a "
         "ScopedAllowBaseSyncPrimitives. If in a test, "
         "use ScopedAllowBaseSyncPrimitivesForTesting.\n"
      << "g_base_sync_primitives_disallowed "
      << g_base_sync_primitives_disallowed()
      << "It can be useful to know that g_blocking_disallowed is "
      << g_blocking_disallowed();
}

void ResetThreadRestrictionsForTesting() {
  g_blocking_disallowed()->Set(false);
  g_singleton_disallowed()->Set(false);
  g_base_sync_primitives_disallowed()->Set(false);
  g_cpu_intensive_work_disallowed()->Set(false);
}

}  // namespace internal

void AssertLongCPUWorkAllowed() {
  CR_DCHECK(!g_cpu_intensive_work_disallowed()->Get())
      << "Function marked as CPU intensive was called from a scope that "
         "disallows this kind of work! Consider making this work "
         "asynchronous.\n"
      << "g_cpu_intensive_work_disallowed "
      << g_cpu_intensive_work_disallowed();
}

void DisallowUnresponsiveTasks() {
  DisallowBlocking();
  DisallowBaseSyncPrimitives();
  g_cpu_intensive_work_disallowed()->Set(true);
}

// static
bool ThreadRestrictions::SetSingletonAllowed(bool allowed) {
  bool previous_disallowed = g_singleton_disallowed()->Get();
  g_singleton_disallowed()->Set(!allowed);
  return !previous_disallowed;
}

// static
void ThreadRestrictions::AssertSingletonAllowed() {
  CR_DCHECK(!g_singleton_disallowed()->Get())
      << "LazyInstance/Singleton is not allowed to be used on this thread. "
         "Most likely it's because this thread is not joinable (or the current "
         "task is running with TaskShutdownBehavior::CONTINUE_ON_SHUTDOWN "
         "semantics), so AtExitManager may have deleted the object on "
         "shutdown, leading to a potential shutdown crash. If you need to use "
         "the object from this context, it'll have to be updated to use Leaky "
         "traits.\n"
      << "g_singleton_disallowed " << g_singleton_disallowed();
}

}  // namespace cr

#endif  // CR_DCHECK_IS_ON()