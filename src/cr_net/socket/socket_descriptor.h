// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CRNET_SOCKET_SOCKET_DESCRIPTOR_H_
#define MINI_CHROMIUM_SRC_CRNET_SOCKET_SOCKET_DESCRIPTOR_H_

#include "cr_base/compiler_platform.h"

#include "cr_net/base/net_export.h"

#if defined(MINI_CHROMIUM_OS_WIN)
#include "cr_base/platform/win/windows_types.h"
#endif  // MINI_CHROMIUM_OS_WIN

namespace cr {
namespace net {

#if defined(MINI_CHROMIUM_OS_WIN)
typedef UINT_PTR SocketDescriptor;
const SocketDescriptor kInvalidSocket = (SocketDescriptor)(~0);
#elif defined(MINI_CHROMIUM_OS_POSIX)
typedef int SocketDescriptor;
const SocketDescriptor kInvalidSocket = -1;
#endif

// Creates  socket. See WSASocket/socket documentation of parameters.
SocketDescriptor CRNET_EXPORT CreatePlatformSocket(int family,
                                                   int type,
                                                   int protocol);

}  // namespace net
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRNET_SOCKET_SOCKET_DESCRIPTOR_H_
