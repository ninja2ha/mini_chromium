// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRBASE_FILES_POSIX_DIR_READER_POSIX_H_
#define MINI_CHROMIUM_SRC_CRBASE_FILES_POSIX_DIR_READER_POSIX_H_

#include "cr_base/complier_platform.h"

// This header provides a class, DirReaderPosix, which allows one to open and
// read from directories without allocating memory. For the interface, see
// the generic fallback in dir_reader_fallback.h.

// Mac note: OS X has getdirentries, but it only works if we restrict Chrome to
// 32-bit inodes. There is a getdirentries64 syscall in 10.6, but it's not
// wrapped and the direct syscall interface is unstable. Using an unstable API
// seems worse than falling back to enumerating all file descriptors so we will
// probably never implement this on the Mac.

#if defined(MINI_CHROMIUM_OS_LINUX)
#include "cr_base/files/posix/dir_reader_linux.h"
#else
#include "cr_base/files/posix/dir_reader_fallback.h"
#endif

namespace cr {

#if defined(MINI_CHROMIUM_OS_LINUX)
typedef DirReaderLinux DirReaderPosix;
#else
typedef DirReaderFallback DirReaderPosix;
#endif

}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRBASE_FILES_POSIX_DIR_READER_POSIX_H_
