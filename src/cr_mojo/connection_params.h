// Copyright 2017 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRMOJO_CONNECTION_PARAMS_H_
#define MINI_CHROMIUM_SRC_CRMOJO_CONNECTION_PARAMS_H_

#include "cr_base/compiler_platform.h"

#include "cr_mojo/mojo_export.h"
#include "cr_mojo/platform/platform_channel_endpoint.h"
#include "cr_mojo/platform/platform_channel_server_endpoint.h"

namespace cr {
namespace mojo {

// A set of parameters used when establishing a connection to another process.
class CRMOJO_EXPORT ConnectionParams {
 public:
  ConnectionParams(const ConnectionParams&) = delete;
  ConnectionParams& operator=(const ConnectionParams&) = delete;

  ConnectionParams();
  explicit ConnectionParams(PlatformChannelEndpoint endpoint);
  explicit ConnectionParams(PlatformChannelServerEndpoint server_endpoint);
  ConnectionParams(ConnectionParams&&);
  ~ConnectionParams();

  ConnectionParams& operator=(ConnectionParams&&);

  const PlatformChannelEndpoint& endpoint() const { return endpoint_; }
  const PlatformChannelServerEndpoint& server_endpoint() const {
    return server_endpoint_;
  }

  PlatformChannelEndpoint TakeEndpoint() { return std::move(endpoint_); }

  PlatformChannelServerEndpoint TakeServerEndpoint() {
    return std::move(server_endpoint_);
  }

 private:
  PlatformChannelEndpoint endpoint_;
  PlatformChannelServerEndpoint server_endpoint_;
};

}  // namespace mojo
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRMOJO_CONNECTION_PARAMS_H_
