// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "cr_net/socket/client_socket_factory.h"

#include <utility>

#include "cr_base/memory/no_destructor.h"

#include "cr_net/socket/tcp_client_socket.h"
#include "cr_net/socket/udp_client_socket.h"

namespace cr {
namespace net {

namespace {

class DefaultClientSocketFactory : public ClientSocketFactory {
 public:
  DefaultClientSocketFactory() {}

  // Note: This code never runs, as the factory is defined as a Leaky singleton.
  ~DefaultClientSocketFactory() override {}

  std::unique_ptr<DatagramClientSocket> CreateDatagramClientSocket(
      DatagramSocket::BindType bind_type) override {
    return std::unique_ptr<DatagramClientSocket>(
        new UDPClientSocket(bind_type));
  }

  std::unique_ptr<TransportClientSocket> CreateTranslateClientSocket(
      const AddressList& addresses) override {
    return std::make_unique<TCPClientSocket>(addresses);
  }
};

}  // namespace

// static
ClientSocketFactory* ClientSocketFactory::GetDefaultFactory() {
  static cr::NoDestructor<DefaultClientSocketFactory> inst;
  return inst.get();
}

}  // namespace net
}  // namespace cr