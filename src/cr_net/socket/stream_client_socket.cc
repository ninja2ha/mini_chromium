// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_net/socket/stream_client_socket.h"

#include "cr_base/logging/logging.h"

namespace cr {
namespace net {

void StreamClientSocket::SetBeforeConnectCallback(
    const BeforeConnectCallback& before_connect_callback) {
  CR_NOTREACHED();
}

StreamClientSocket::SocketMemoryStats::SocketMemoryStats()
    : total_size(0), buffer_size(0), cert_count(0), cert_size(0) {}

StreamClientSocket::SocketMemoryStats::~SocketMemoryStats() = default;

}  // namespace net
}  // namespace cr
