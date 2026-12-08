// Copyright 2018 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// * VERSION: 91.0.4472.169

#ifndef MINI_CHROMIUM_SRC_CRMOJO_PLATFORM_PLATFORM_CHANNEL_SERVER_ENDPOINT_H_
#define MINI_CHROMIUM_SRC_CRMOJO_PLATFORM_PLATFORM_CHANNEL_SERVER_ENDPOINT_H_

#include "cr_base/compiler_specific.h"

#include "cr_mojo/mojo_export.h"
#include "cr_mojo/platform/platform_handle.h"

namespace cr {
namespace mojo {

// A PlatformHandle with a little extra type information to convey that it's
// a channel server endpoint, i.e. a handle that can be used to send invitations
// as |MOJO_INVITATION_TRANSPORT_TYPE_CHANNEL_SERVER| to a remote
// PlatformChannelEndpoint.
class CRMOJO_EXPORT PlatformChannelServerEndpoint {
 public:
   PlatformChannelServerEndpoint(const PlatformChannelServerEndpoint &) =
       delete;
   PlatformChannelServerEndpoint &
   operator=(const PlatformChannelServerEndpoint &) = delete;

   PlatformChannelServerEndpoint();
   PlatformChannelServerEndpoint(PlatformChannelServerEndpoint &&other);
   explicit PlatformChannelServerEndpoint(PlatformHandle handle);
   ~PlatformChannelServerEndpoint();

   PlatformChannelServerEndpoint &
   operator=(PlatformChannelServerEndpoint &&other);

   bool is_valid() const { return handle_.is_valid(); }
   void reset();
   PlatformChannelServerEndpoint Clone() const;

   const PlatformHandle &platform_handle() const { return handle_; }

   PlatformHandle TakePlatformHandle() CR_WARN_UNUSED_RESULT {
     return std::move(handle_);
  }

 private:
  PlatformHandle handle_;
};

}  // namespace mojo
}  // namespace cr

#endif  // MINI_CHROMIUM_SRC_CRMOJO_PLATFORM_PLATFORM_CHANNEL_SERVER_ENDPOINT_H_
