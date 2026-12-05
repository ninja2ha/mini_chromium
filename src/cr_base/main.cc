#include <stdio.h>

#include <thread>

#include "cr_base/logging/logging.h"
#include "cr_base/logging/apple/logging_apple.h"
#include "cr_base/threading/thread_local.h"
#include "cr_base/memory/no_destructor.h"
#include "cr_base/strings/string_number_conversions.h"
#include "cr_base/threading/thread_checker.h"
#include "cr_base/memory/ref_counted.h"
#include "cr_base/memory/weak_ptr.h"
#include "cr_base/json/json_writer.h"
#include "cr_base/values.h"
#include "cr_base/synchronization/waitable_event.h"
#include "cr_base/time/time.h"
#include "cr_base/process/launch.h"
#include "cr_base/buffer/byte_buffer.h"

#if defined(_MSC_VER)
#pragma comment(lib, "winmm")
#pragma comment(lib, "shlwapi")
#pragma comment(lib, "version")
#pragma comment(lib, "userenv")
#endif

class Test : public cr::RefCounted<Test> {
 public:
  Test() {}
  virtual ~Test() { CR_LOG(Info) << "~Test";}

 private:

  cr::WeakPtrFactory<Test> weak_factory_{this};
};

cr::ThreadLocalOwnedPointer<Test>* get_tls() {
  static cr::NoDestructor<cr::ThreadLocalOwnedPointer<Test>> tls;
  return tls.get();
}

int main(int argc, char* argv[]) {
  cr::logging::Config& config = CR_DEFAULT_LOGGING_CONFIG;
  config.logging_dest = cr::logging::LOG_TO_STDERR;
  config.enable_timedate = true;
  config.enable_tickcount = false;
  config.min_severity = cr::logging::kLogInfo;
  cr::logging::InitializeConfig(config);

  CR_LOG(Info) << "hello world.";
  CR_LOG(Warning) << "hello world.";
  CR_LOG(Error) << "a123456";

  {
    cr::RefPtr<Test> test = cr::MakeRefCounted<Test>();
  }

  auto dic = std::make_unique<cr::DictionaryValue>();
  dic->SetStringKey("key", "123456");

  std::string json;
  cr::JSONWriter::Write(*dic, &json);

  CR_LOG(Info) << "json: " << json;

  ///cr::RaiseProcessToHighPriority();
#if defined(MINI_CHROMIUM_OS_WIN)
  cr::CommandLine::Init(argc, argv);
  auto* cmdline = cr::CommandLine::ForCurrentProcess();
  cr::LaunchElevatedProcess(*cmdline, cr::LaunchOptions());
#endif

  cr::WaitableEvent we(cr::WaitableEvent::MANUAL);
  we.TimedWait(cr::TimeDelta::FromSeconds(5));
  return 0;
}