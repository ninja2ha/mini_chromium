// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef MINI_CHROMIUM_SRC_CRNET_SOCKET_TCP_SERVER_SOCKET_H_
#define MINI_CHROMIUM_SRC_CRNET_SOCKET_TCP_SERVER_SOCKET_H_

#include <memory>

#include "cr_net/base/net_export.h"
#include "cr_net/base/completion_callback.h"
#include "cr_net/socket/stream_server_socket.h"
#include "cr_net/socket/socket_descriptor.h"
#include "cr_net/socket/tcp_socket.h"

namespace cr {
namespace net {

// included in cr_base/net/ip_endpoint.h
class IPEndPoint;

// A server socket that uses TCP as the transport layer.
class CRNET_EXPORT TCPServerSocket : public StreamServerSocket {
 public:
  TCPServerSocket(const TCPServerSocket&) = delete;
  TCPServerSocket& operator=(const TCPServerSocket&) = delete;

  TCPServerSocket();

  // Adopts the provided socket, which must not be a connected socket.
  explicit TCPServerSocket(std::unique_ptr<TCPSocket> socket);

  ~TCPServerSocket() override;

  // Takes ownership of |socket|, which has been opened, but may or may not be
  // bound or listening. The caller must determine this based on the provenance
  // of the socket and act accordingly. The socket may have connections waiting
  // to be accepted, but must not be actually connected.
  int AdoptSocket(SocketDescriptor socket);

  // net::ServerSocket implementation.
  int Listen(const IPEndPoint& address, int backlog) override;
  int GetLocalAddress(IPEndPoint* address) const override;
  int Accept(std::unique_ptr<StreamClientSocket>* socket,
             CompletionOnceCallback callback) override;
  int Accept(std::unique_ptr<StreamClientSocket>* socket,
             CompletionOnceCallback callback,
             IPEndPoint* peer_address) override;

  // Detaches from the current thread, to allow the socket to be transferred to
  // a new thread. Should only be called when the object is no longer used by
  // the old thread.
  void DetachFromThread();

 private:
  // Converts |accepted_socket_| and stores the result in
  // |output_accepted_socket|.
  // |output_accepted_socket| is untouched on failure. But |accepted_socket_| is
  // set to NULL in any case.
  int ConvertAcceptedSocket(
      int result,
      std::unique_ptr<StreamClientSocket>* output_accepted_socket,
      IPEndPoint* output_accepted_address);
  // Completion callback for calling TCPSocket::Accept().
  void OnAcceptCompleted(
      std::unique_ptr<StreamClientSocket>* output_accepted_socket,
      IPEndPoint* output_accepted_address,
      CompletionOnceCallback forward_callback,
      int result);

  std::unique_ptr<TCPSocket> socket_;

  std::unique_ptr<TCPSocket> accepted_socket_;
  IPEndPoint accepted_address_;
  bool pending_accept_;
};

}  // namespace net
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRNET_SOCKET_TCP_SERVER_SOCKET_H_
