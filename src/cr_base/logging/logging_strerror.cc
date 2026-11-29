// Copyright (c) 2006-2009 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_base/logging/logging_strerror.h"

#include "cr_base/compiler_platform.h"

#if defined(MINI_CHROMIUM_OS_WIN)
#include <stdio.h>
typedef struct IUnknown IUnknown;  // fix bugs in vs2017_xp.
#include <windows.h>

#include <type_traits>

#elif defined(MINI_CHROMIUM_OS_POSIX)
#include <errno.h>
#include <stdio.h>
#include <string.h>

#endif  // defined(MINI_CHROMIUM_OS_POSIX)

#if defined(MINI_CHROMIUM_OS_MAC)
#include <servers/bootstrap.h>
#endif  // defined(MINI_CHROMIUM_OS_MAC)

namespace cr {
namespace logging {

#if defined(MINI_CHROMIUM_OS_WIN)
namespace {
// Copied from chromium/base/strings/sys_string_conversions_win.cc
std::string WideToUTF8(const std::wstring& wide) {
  int wide_length = static_cast<int>(wide.length());
  if (wide_length == 0) {
    return std::string();
  }

  // Compute the length of the buffer we'll need.
  int charcount = WideCharToMultiByte(CP_UTF8, 0, wide.data(), wide_length,
                                      NULL, 0, NULL, NULL);
  if (charcount <= 0) {
    return std::string();
  }

  std::string mb;
  mb.resize(static_cast<size_t>(charcount));
  WideCharToMultiByte(CP_UTF8, 0, wide.data(), wide_length, &mb[0], charcount,
                      NULL, NULL);

  return mb;
}
}  // namespace

std::wstring StrErrorW(SystemErrorCode error) {
  constexpr DWORD kBufferSize = 256;

  wchar_t message[kBufferSize];

  // |msg_len| excluding the terminating null character.
  DWORD message_len = ::FormatMessageW(
      FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, // dwFlags
      nullptr, // lpSource
      error,   // dwMessageId
      0,       // dwLanguageId
      message,
      kBufferSize,
      nullptr);// Arguments
  if (message_len == 0) {
    DWORD last_error = ::GetLastError();
    swprintf_s(message,
               kBufferSize, 
               L"Error(%08X) while retrieving error. (%08X)", 
               last_error, error);
    return std::wstring(message);
  }

  // Messages returned by system end with line breaks. so remove it.
  while (message_len != 0) {
    if (message[message_len - 1] == '\r' ||
        message[message_len - 1] == '\n') {
      message_len--;
      continue;
    }
    break;
  }

  return message_len == 0 ? std::wstring() : std::wstring(message, message_len);
}

std::string StrError(SystemErrorCode error) {
  return WideToUTF8(StrErrorW(error));
}

#elif defined(MINI_CHROMIUM_OS_POSIX)

#if defined(__GLIBC__)
#define USE_HISTORICAL_STRERRO_R 1
#else
#define USE_HISTORICAL_STRERRO_R 0
#endif

#if USE_HISTORICAL_STRERRO_R && defined(__GNUC__)
// GCC will complain about the unused second wrap function unless we tell it
// that we meant for them to be potentially unused, which is exactly what this
// attribute is for.
#define POSSIBLY_UNUSED __attribute__((unused))
#else
#define POSSIBLY_UNUSED
#endif

#if USE_HISTORICAL_STRERRO_R
// glibc has two strerror_r functions: a historical GNU-specific one that
// returns type char *, and a POSIX.1-2001 compliant one available since 2.3.4
// that returns int. This wraps the GNU-specific one.
static void POSSIBLY_UNUSED wrap_posix_strerror_r(
    char *(*strerror_r_ptr)(int, char *, size_t),
    int err,
    char *buf,
    size_t len) {
  // GNU version.
  char *rc = (*strerror_r_ptr)(err, buf, len);
  if (rc != buf) {
    // glibc did not use buf and returned a static string instead. Copy it
    // into buf.
    buf[0] = '\0';
    strncat(buf, rc, len - 1);
  }
  // The GNU version never fails. Unknown errors get an "unknown error" message.
  // The result is always null terminated.
}
#else
// Wrapper for strerror_r functions that implement the POSIX interface. POSIX
// does not define the behaviour for some of the edge cases, so we wrap it to
// guarantee that they are handled. This is compiled on all POSIX platforms, but
// it will only be used on Linux if the POSIX strerror_r implementation is
// being used (see below).
static void POSSIBLY_UNUSED wrap_posix_strerror_r(
    int (*strerror_r_ptr)(int, char *, size_t),
    int err,
    char *buf,
    size_t len) {
  int old_errno = errno;
  // Have to cast since otherwise we get an error if this is the GNU version
  // (but in such a scenario this function is never called). Sadly we can't use
  // C++-style casts because the appropriate one is reinterpret_cast but it's
  // considered illegal to reinterpret_cast a type to itself, so we get an
  // error in the opposite case.
  int result = (*strerror_r_ptr)(err, buf, len);
  if (result == 0) {
    // POSIX is vague about whether the string will be terminated, although
    // it indirectly implies that typically ERANGE will be returned, instead
    // of truncating the string. We play it safe by always terminating the
    // string explicitly.
    buf[len - 1] = '\0';
  } else {
    // Error. POSIX is vague about whether the return value is itself a system
    // error code or something else. On Linux currently it is -1 and errno is
    // set. On BSD-derived systems it is a system error and errno is unchanged.
    // We try and detect which case it is so as to put as much useful info as
    // we can into our message.
    int strerror_error;  // The error encountered in strerror
    int new_errno = errno;
    if (new_errno != old_errno) {
      // errno was changed, so probably the return value is just -1 or something
      // else that doesn't provide any info, and errno is the error.
      strerror_error = new_errno;
    } else {
      // Either the error from strerror_r was the same as the previous value, or
      // errno wasn't used. Assume the latter.
      strerror_error = result;
    }
    // snprintf truncates and always null-terminates.
    snprintf(buf,
             len,
             "Error %d while retrieving error %d",
             strerror_error,
             err);
  }
  errno = old_errno;
}

#endif

void SafeStrError(SystemErrorCode error_code, char *buf, size_t len) {
  if (buf == nullptr) {
    return;
  }
  // If using glibc (i.e., Linux), the compiler will automatically select the
  // appropriate overloaded function based on the function type of strerror_r.
  // The other one will be elided from the translation unit since both are
  // static.
  wrap_posix_strerror_r(&strerror_r, error_code, buf, len);
}

std::string StrError(SystemErrorCode error_code) {
  constexpr int buffer_size = 256;
  char buf[buffer_size];

  SafeStrError(error_code, buf, sizeof(buf));
  return std::string(buf);
}
#endif  // defined(MINI_CHROMIUM_OS_WIN)

#if defined(MINI_CHROMIUM_OS_APPLE)
namespace {
std::string FormatMachErrorNumber(mach_error_t mach_err) {
  constexpr size_t kBufferSize = 32;
  // For the os/kern subsystem, give the error number in decimal as in
  // <mach/kern_return.h>. Otherwise, give it in hexadecimal to make it easier
  // to visualize the various bits. See <mach/error.h>.
  char buf[kBufferSize] = {0};

  if (mach_err >= 0 && mach_err < KERN_RETURN_MAX) {
    snprintf(buf, kBufferSize, " (%d)", mach_err);
  }
  else {
    snprintf(buf, kBufferSize, " (%08X)", mach_err);
  }
  return std::string(buf);
}
}  // namespace

std::string StrMachError(mach_error_t mach_err) {
  const char* mach_str = mach_error_string(mach_err);

  std::string str;
  if (mach_str)
   str += mach_str;
  str += FormatMachErrorNumber(mach_err);
  return str;
}

#if defined(MINI_CHROMIUM_OS_MAC)
std::string StrBootstrapError(kern_return_t bootstrap_err) {
  constexpr size_t kBufferSize = 32;
  char buf[kBufferSize] = { 0 };

  const char* bootstrap_str = bootstrap_strerror(bootstrap_err);

  std::string str;
  if (bootstrap_str)
    str += bootstrap_str;

  switch (bootstrap_err) {
    case BOOTSTRAP_SUCCESS:
    case BOOTSTRAP_NOT_PRIVILEGED:
    case BOOTSTRAP_NAME_IN_USE:
    case BOOTSTRAP_UNKNOWN_SERVICE:
    case BOOTSTRAP_SERVICE_ACTIVE:
    case BOOTSTRAP_BAD_COUNT:
    case BOOTSTRAP_NO_MEMORY:
    case BOOTSTRAP_NO_CHILDREN: {
      // Show known bootstrap errors in decimal because that's how they're
      // defined in <servers/bootstrap.h>.
      snprintf(buf, kBufferSize, " (%d)", bootstrap_err);
      str += buf;
      break;
    }

    default: {
      // bootstrap_strerror passes unknown errors to mach_error_string, so
      // format them as they would be if they were handled by
      // MachErrorMessage.
      str += FormatMachErrorNumber(bootstrap_err);
      break;
    }
  }
  return str;
}
#endif  // defined(MINI_CHROMIUM_OS_MAC)
#endif  // defined(MINI_CHROMIUM_OS_APPLE)

}  // nmaespace logging
}  // namespace cr

