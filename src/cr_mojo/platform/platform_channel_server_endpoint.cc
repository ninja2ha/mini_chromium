// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_mojo/platform/platform_channel_server_endpoint.h"

namespace cr {
namespace mojo {

PlatformChannelServerEndpoint::PlatformChannelServerEndpoint() = default;

PlatformChannelServerEndpoint::PlatformChannelServerEndpoint(
    PlatformChannelServerEndpoint&& other) = default;

PlatformChannelServerEndpoint::PlatformChannelServerEndpoint(
    PlatformHandle handle)
    : handle_(std::move(handle)) {}

PlatformChannelServerEndpoint::~PlatformChannelServerEndpoint() = default;

PlatformChannelServerEndpoint& PlatformChannelServerEndpoint::operator=(
    PlatformChannelServerEndpoint&& other) = default;

void PlatformChannelServerEndpoint::reset() {
  handle_.reset();
}

PlatformChannelServerEndpoint PlatformChannelServerEndpoint::Clone() const {
  return PlatformChannelServerEndpoint(handle_.Clone());
}

}  // namespace mojo
}  // namespace cr
