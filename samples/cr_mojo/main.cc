#include <iostream>
#include <memory>

#include "cr_base/logging/logging.h"
#include "cr_base/at_exit.h"
#include "cr_base/command_line.h"
#include "cr_base/compiler_platform.h"

#include "cr_event/buffer/io_buffer.h"
#include "cr_event/single_thread_task_executor.h"
#include "cr_event/run_loop.h"
#include "cr_event/threading/thread.h"

#include "cr_mojo/channel.h"

#if defined(MINI_CHROMIUM_OS_APPLE)
#include "cr_base/platform/apple/scoped_nsautorelease_pool.h"
#endif

using namespace std;

namespace {

using CrChannel = cr::mojo::Channel;
using CrPlatformNamedChannel = cr::mojo::NamedPlatformChannel;

// -- Server Channel -----------------------------------------------------------

class ServerChannel : public CrChannel::Delegate {
 public:
  explicit ServerChannel(CrPlatformNamedChannel::ServerName server_name)
      : server_name_(std::move(server_name)) {}
  virtual ~ServerChannel() {
    Uninit();
  }

  bool Init(cr::RefPtr<cr::SingleThreadTaskRunner> io_task_runner) {
    CrPlatformNamedChannel::Options options;
    options.server_name = server_name_;
    channel_ = CrChannel::CreateNamedServer(
        this, options, &server_name_,  io_task_runner);
    if (channel_) {
      channel_->Start();
      return true;
    }
    return !!channel_.get();
  }

  void Uninit() {
    if (channel_) {
      std::move(channel_)->ShutDown();
    }
  }

  const CrPlatformNamedChannel::ServerName& server_name() const {
    return server_name_;
  }

  void SendMessage(std::string message) {
    if (channel_) {
      auto io_buf = cr::MakeRefCounted<cr::StringIOBuffer>(std::move(message));
      channel_->Write(std::move(io_buf));
    }
  }

 private:
  // cr::mojo::Channel::Delegate methods:
  CrChannel::DispatchResult OnChannelDispatchMessage(
      cr::Span<const char> buffer,  size_t* size_hint) override {
    *size_hint = buffer.size();
    cr::StringPiece message(buffer.data(), buffer.size());

    CR_LOG(Info) << "CLIENT => " << message;

    std::string replay = "received message, ";
    replay += std::string(message);
    SendMessage(std::move(replay));
    return CrChannel::DispatchResult::kOK;
  }

  // Notify that an error has occured and the Channel will cease operation.
  void OnChannelError(CrChannel::Error error) override {
    CR_LOG(Info) << "The client has disconnected.";
  }

  cr::RefPtr<CrChannel> channel_;
  CrPlatformNamedChannel::ServerName server_name_;
};

// -- Client Channel -----------------------------------------------------------

class ClientChannel : public CrChannel::Delegate {
 public:
  ClientChannel() = default;
  virtual ~ClientChannel() {
    Uninit();
  }

  bool Init(const CrPlatformNamedChannel::ServerName& server_name,
            cr::RefPtr<cr::SingleThreadTaskRunner> io_task_runner) {
     channel_ = CrChannel::CreateNamedClient(this, server_name, io_task_runner);
     if (channel_) {
       channel_->Start();
     }
     return !!channel_.get();
  }

  void Uninit() {
    if (channel_) {
      std::move(channel_)->ShutDown();
    }
  }

  void SendMessage(std::string message) {
    if (channel_) {
      auto io_buf = cr::MakeRefCounted<cr::StringIOBuffer>(std::move(message));
      channel_->Write(std::move(io_buf));
    }
  }

 private:
  // cr::mojo::Channel::Delegate methods:
  CrChannel::DispatchResult OnChannelDispatchMessage(
      cr::Span<const char> buffer, size_t* size_hint) override {
    *size_hint = buffer.size();
    cr::StringPiece message(buffer.data(), buffer.size());
    CR_LOG(Info) << "SERVER => " << message;
    return CrChannel::DispatchResult::kOK;
  }

  // Notify that an error has occured and the Channel will cease operation.
  void OnChannelError(CrChannel::Error error) override {
    CR_LOG(Info) << "The server has been closed.";
  }

  cr::RefPtr<CrChannel> channel_;
};

// -- --------------------------------------------------------------------------

void InitLogging() {
  cr::logging::Config& config = CR_DEFAULT_LOGGING_CONFIG;
  config.logging_dest = cr::logging::LOG_TO_STDERR;
  cr::logging::InitializeConfig(config);
}

int RunMojoMain(int argc, char* argv[]) {
  cr::AtExitManager at_exit;

  cr::Thread io_thread("io_thread");
  cr::Thread::Options io_thread_option;
  io_thread_option.message_pump_type = cr::MessagePumpType::IO;
  CR_CHECK(io_thread.StartWithOptions(io_thread_option));

  // a random name server.
  auto server_channel = std::make_unique<ServerChannel>(
      CrPlatformNamedChannel::ServerName());
  CR_CHECK(server_channel->Init(io_thread.task_runner()));

  auto client_channel = std::make_unique<ClientChannel>();
  CR_CHECK(client_channel->Init(server_channel->server_name(),
                                io_thread.task_runner()));

  std::string client_message;
  while(std::getline(std::cin, client_message)) {
    client_channel->SendMessage(client_message);
  }

  client_channel.reset();
  server_channel.reset();

  io_thread.Stop();
  return 0;
}

}  // namespace

////////////////////////////////////////////////////////////////////////////////

int main(int argc, char* argv[]) {
#if defined(MINI_CHROMIUM_OS_APPLE)
  cr::apple::ScopedNSAutoreleasePool auto_release_pool;
#endif
  InitLogging();
  return RunMojoMain(argc, argv);
}