// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CRBASE_LOGGING_MAC_LOGGING_MAC_H_
#define MINI_CHROMIUM_SRC_CRBASE_LOGGING_MAC_LOGGING_MAC_H_

#include "cr_base/base_export.h"
#include "cr_base/logging/logging.h"
#include "cr_base/logging/logging_strerror.h"

// Use the CR_OSSTATUS_LOG family to log messages related to errors in Mac OS X
// system routines that report status via an OSStatus or OSErr value. It is
// similar to the CR_PLOG family which operates on errno, but because there is no
// global (or thread-local) OSStatus or OSErr value, the specific error must
// be supplied as an argument to the CR_OSSTATUS_LOG macro. The message logged
// will contain the symbolic constant name corresponding to the status value,
// along with the value itself.
//
// OSErr is just an older 16-bit form of the newer 32-bit OSStatus. Despite
// the name, CR_OSSTATUS_LOG can be used equally well for OSStatus and OSErr.
#define CR_OSSTATUS_LOG(severity, status)                                      \
    CR_TLOG(severity, ::cr::logging::StrOSStatus(status))
#define CR_OSSTATUS_LOG_IF(severity, condition, status)                        \
    CR_TLOG_IF(severity, condition, ::cr::logging::StrOSStatus(status))

#define CR_OSSTATUS_VLOG(verbose_level, status)                                \
    CR_TVLOG(verbose_level, ::cr::logging::StrOSStatus(status))
#define CR_OSSTATUS_VLOG_IF(verbose_level, condition, status)                  \
    CR_TVLOG_IF(verbose_level, condition, ::cr::logging::StrOSStatus(status))

#define CR_OSSTATUS_CHECK(condition, status)                                   \
    CR_TCHECK(condition, ::cr::logging::StrOSStatus(status)))

#if defined(NDEBUG)
#define CR_OSSTATUS_DLOG(severity, status)                                     \
  CR_EAT_STREAM_PARAMETERS(severity || status)
#define CR_OSSTATUS_DLOG_IF(severity, condition, status)                       \
  CR_EAT_STREAM_PARAMETERS(severity || condition || status)
#define CR_OSSTATUS_DVLOG(verbose_level, status)                               \
  CR_EAT_STREAM_PARAMETERS(verbose_level || status)
#define CR_OSSTATUS_DVLOG_IF(verbose_level, status)                            \
  CR_EAT_STREAM_PARAMETERS(verbose_level || condition || status)
#define CR_OSSTATUS_DCHECK(condition, status)                                  \
  CR_EAT_STREAM_PARAMETERS(condition || status)
#else
#define CR_OSSTATUS_DLOG(severity, status) CR_OSSTATUS_LOG(severity, status)
#define CR_OSSTATUS_DLOG_IF(severity, condition, status)                       \
    CR_OSSTATUS_LOG_IF(severity, condition, status)
#define CR_OSSTATUS_DVLOG(verbose_level, status)                               \
    CR_OSSTATUS_VLOG(verbose_level, status)
#define CR_OSSTATUS_DVLOG_IF(verbose_level, status)                            \
    CR_OSSTATUS_VLOG_IF(verbose_level, status)
#define CR_OSSTATUS_DCHECK(condition, status)                                  \
    CR_OSSTATUS_CHECK(condition, status)
#endif

// Use the CR_MACH_LOG family of macros along with a mach_error_t
// (kern_return_t) containing a Mach error. The error value will be decoded so
// that logged messages explain the error.
//
// Use the CR_BOOTSTRAP_LOG family of macros specifically for errors that occur
// while interoperating with the bootstrap subsystem. These errors will first
// be looked up as bootstrap error messages. If no match is found, they will
// be treated as generic Mach errors, as in CR_MACH_LOG.
//
// Examples:
//
//   kern_return_t kr = mach_timebase_info(&info);
//   if (kr != KERN_SUCCESS) {
//     CR_MACH_LOG(ERROR, kr) << "mach_timebase_info";
//   }
//
//   kr = vm_deallocate(task, address, size);
//   CR_MACH_DCHECK(kr == KERN_SUCCESS, kr) << "vm_deallocate";

#define CR_MACH_LOG(severity, mach_err)                                        \
    CR_TLOG(severity, ::cr::logging::StrMachError(mach_err))
#define CR_MACH_LOG_IF(severity, condition, mach_err)                          \
    CR_TLOG_IF(severity, condition, ::cr::logging::StrMachError(mach_err))

#define CR_MACH_VLOG(verbose_level, mach_err)                                  \
    CR_TVLOG(verbose_level, ::cr::logging::StrMachError(mach_err))
#define CR_MACH_VLOG_IF(verbose_level, condition, mach_err)                    \
    CR_TVLOG_IF(verbose_level, condition,                                      \
                ::cr::logging::StrMachError(mach_err))

#define CR_MACH_CHECK(condition, mach_err)                                     \
    CR_TCHECK(condition, ::cr::logging::StrMachError(mach_err))

#if defined(NDEBUG)
#define CR_MACH_DLOG(severity, mach_err)                                       \
  CR_EAT_STREAM_PARAMETERS(severity || mach_err)
#define CR_MACH_DLOG_IF(severity, condition, mach_err)                         \
  CR_EAT_STREAM_PARAMETERS(severity || condition || mach_err)
#define CR_MACH_DVLOG(verbose_level, mach_err)                                 \
  CR_EAT_STREAM_PARAMETERS(verbose_level || mach_err)
#define CR_MACH_DVLOG_IF(verbose_level, mach_err)                              \
  CR_EAT_STREAM_PARAMETERS(verbose_level || condition || mach_err)
#define CR_MACH_DCHECK(condition, mach_err)                                    \
  CR_EAT_STREAM_PARAMETERS(condition || mach_err)
#else
#define CR_MACH_DLOG(severity, mach_err) CR_MACH_LOG(severity, mach_err)
#define CR_MACH_DLOG_IF(severity, condition, mach_err)                         \
    CR_MACH_LOG_IF(severity, condition, mach_err)
#define CR_MACH_DVLOG(verbose_level, mach_err)                                 \
    CR_MACH_VLOG(verbose_level, mach_err)
#define CR_MACH_DVLOG_IF(verbose_level, mach_err)                              \
    CR_MACH_VLOG_IF(verbose_level, mach_err)
#define CR_MACH_DCHECK(condition, mach_err)                                    \
    CR_MACH_CHECK(condition, mach_err)
#endif



#endif  // MINI_CHROMIUM_SRC_CRBASE_LOGGING_MAC_LOGGING_MAC_H_