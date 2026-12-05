// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRBASE_THREADING_PLATFORM_THREAD_H_
#define MINI_CHROMIUM_SRC_CRBASE_THREADING_PLATFORM_THREAD_H_

#include "cr_base/base_export.h"
#include "cr_base/time/time.h"
#include "cr_base/threading/platform_thread_types.h"

namespace cr {

// Valid values for priority of Thread::Options and SimpleThread::Options, and
// SetCurrentThreadPriority(), listed in increasing order of importance.
enum class ThreadPriority : int {
  // Suitable for threads that shouldn't disrupt high priority work.
  BACKGROUND,
  // Default priority level.
  NORMAL,
  // Suitable for threads which generate data for the display (at ~60Hz).
  DISPLAY,
  // Suitable for low-latency, glitch-resistant audio.
  REALTIME_AUDIO,
};

namespace PlatformThread {

// Yield the current thread so another thread can be scheduled.
CRBASE_EXPORT void YieldCurrentThread();

// Sleeps for the specified duration (real-time; ignores time overrides).
// Note: The sleep duration may be in cr::Time or cr::TimeTicks, depending
// on platform. 
CRBASE_EXPORT void Sleep(cr::TimeDelta duration);

// Sets the thread name visible to debuggers/tools. This will try to
// initialize the context for current thread unless it's a WorkerThread.
CRBASE_EXPORT void SetName(const std::string& name);

// Gets the thread name, if previously set by SetName.
CRBASE_EXPORT const char* GetName();

// -- Thread Creating ----------------------------------------------------------

// Implement this interface to run code on a background thread.  Your
// ThreadMain method will be called on the newly created thread.
class CRBASE_EXPORT Delegate {
public:
  // The interval at which the thread expects to have work to do. Zero if
  // unknown. (Example: audio buffer duration for real-time audio.) Is used to
  // optimize the thread real-time behavior. Is called on the newly created
  // thread before ThreadMain().
  virtual TimeDelta GetRealtimePeriod();

  virtual void ThreadMain() = 0;

protected:
  virtual ~Delegate() = default;
};


// CreateWithPriority() does the same thing as Create() except the priority of
// the thread is set based on |priority|.
CRBASE_EXPORT bool CreateWithPriority(size_t stack_size, Delegate *delegate,
                                      PlatformThreadHandle *thread_handle,
                                      ThreadPriority priority);

// Creates a new thread.  The |stack_size| parameter can be 0 to indicate
// that the default stack size should be used.  Upon success,
// |*thread_handle| will be assigned a handle to the newly created thread,
// and |delegate|'s ThreadMain method will be executed on the newly created
// thread.
// NOTE: When you are done with the thread handle, you must call Join to
// release system resources associated with the thread.  You must ensure that
// the Delegate object outlives the thread.
inline bool Create(size_t stack_size,
                    Delegate* delegate,
                    PlatformThreadHandle* thread_handle) {
  return CreateWithPriority(stack_size, delegate, thread_handle,
                            ThreadPriority::NORMAL);
}

// CreateNonJoinable() does the same thing as Create() except the thread
// cannot be Join()'d.  Therefore, it also does not output a
// PlatformThreadHandle.
CRBASE_EXPORT bool CreateNonJoinable(size_t stack_size, Delegate* delegate);

// CreateNonJoinableWithPriority() does the same thing as CreateNonJoinable()
// except the priority of the thread is set based on |priority|.
CRBASE_EXPORT bool CreateNonJoinableWithPriority(size_t stack_size,
                                                 Delegate* delegate,
                                                 ThreadPriority priority);

// Joins with a thread created via the Create function.  This function blocks
// the caller until the designated thread exits.  This will invalidate
// |thread_handle|.
CRBASE_EXPORT void Join(PlatformThreadHandle thread_handle);

// Detaches and releases the thread handle. The thread is no longer joinable
// and |thread_handle| is invalidated after this call.
CRBASE_EXPORT void Detach(PlatformThreadHandle thread_handle);

// Returns true if SetCurrentThreadPriority() should be able to increase the
// priority of a thread to |priority|.
CRBASE_EXPORT bool CanIncreaseThreadPriority(ThreadPriority priority);

// Toggles the current thread's priority at runtime.
//
// A thread may not be able to raise its priority back up after lowering it if
// the process does not have a proper permission, e.g. CAP_SYS_NICE on Linux.
// A thread may not be able to lower its priority back down after raising it
// to REALTIME_AUDIO.
//
// This function must not be called from the main thread on Mac. This is to
// avoid performance regressions (https://crbug.com/601270).
//
// Since changing other threads' priority is not permitted in favor of
// security, this interface is restricted to change only the current thread
// priority (https://crbug.com/399473).
CRBASE_EXPORT void SetCurrentThreadPriority(ThreadPriority priority);

CRBASE_EXPORT ThreadPriority GetCurrentThreadPriority();

// Returns a realtime period provided by |delegate|.
CRBASE_EXPORT TimeDelta GetRealtimePeriod(Delegate* delegate);

// Returns the default thread stack size set by chrome. If we do not
// explicitly set default size then returns 0.
CRBASE_EXPORT size_t GetDefaultThreadStackSize();

#if defined(MINI_CHROMIUM_OS_APPLE)
// Stores the period value in TLS.
CRBASE_EXPORT void SetCurrentThreadRealtimePeriodValue(
    TimeDelta realtime_period);
#endif

}  // namespace PlatformThread
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_THREADING_PLATFORM_THREAD_H_
