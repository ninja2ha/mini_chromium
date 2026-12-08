// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#include "cr_mojo/platform/named_platform_channel.h"

#include "cr_base/logging/logging.h"
#include "cr_base/strings/utf_string_conversions.h"

namespace cr {
namespace mojo {

NamedPlatformChannel::NamedPlatformChannel(const Options& options) {
  server_endpoint_ = PlatformChannelServerEndpoint(
      CreateServerEndpoint(options, &server_name_));
}

NamedPlatformChannel::NamedPlatformChannel(NamedPlatformChannel&& other) =
    default;

NamedPlatformChannel::~NamedPlatformChannel() = default;

NamedPlatformChannel& NamedPlatformChannel::operator=(
    NamedPlatformChannel&& other) = default;

// static
NamedPlatformChannel::ServerName NamedPlatformChannel::ServerNameFromUTF8(
    cr::StringPiece name) {
#if defined(MINI_CHROMIUM_OS_WIN)
  return cr::UTF8ToWide(name);
#else
  return NamedPlatformChannel::ServerName(name);
#endif
}

// static
PlatformChannelEndpoint NamedPlatformChannel::ConnectToServer(
    const ServerName& server_name) {
  CR_DCHECK(!server_name.empty());
  return CreateClientEndpoint(server_name);
}

}  // namespace mojo
}  // namespace cr
