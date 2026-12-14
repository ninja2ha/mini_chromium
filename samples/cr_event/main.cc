#include "cr_base/logging/logging.h"
#include "cr_base/at_exit.h"
#include "cr_base/functional/bind.h"
#include "cr_base/functional/callback.h"
#include "cr_base/compiler_platform.h"

#include "cr_event/run_loop.h"
#include "cr_event/timer/timer.h"
#include "cr_event/current_thread.h"
#include "cr_event/single_thread_task_executor.h"
#include "cr_event/sequenced_task_runner_handle.h"
#include "cr_event/thread_pool.h"
#include "cr_event/power_monitor/power_monitor.h"
#include "cr_event/power_monitor/power_monitor_device_source.h"
#include "cr_event/buffer/io_buffer_pool.h"

#if defined(MINI_CHROMIUM_OS_APPLE)
#include "cr_base/platform/apple/scoped_nsautorelease_pool.h"
#include "cr_base/platform/apple/mac_util.h"
#endif

int main(int argc, const char* argv[]) {
#if defined(MINI_CHROMIUM_OS_APPLE)
  cr::apple::ScopedNSAutoreleasePool auto_release;
#endif

  cr::logging::Config& config = CR_DEFAULT_LOGGING_CONFIG;
  config.logging_dest = cr::logging::LOG_TO_STDERR;
  config.verbose_lowest_level = 0;
  config.enable_timedate = true;
  config.enable_tickcount = false;
  cr::logging::InitializeConfig(config);

  cr::AtExitManager at_exit;

#if defined(MINI_CHROMIUM_OS_APPLE)
  CR_LOG(Info) << "MacOSVersion:" << cr::apple::MacOSVersion();
#endif

  cr::SingleThreadTaskExecutor task_executor(cr::MessagePumpType::UI);
  cr::PowerMonitor::Initialize(std::make_unique<cr::PowerMonitorDeviceSource>());

  cr::SequencedTaskRunnerHandle::Get()->PostTask(
      CR_FROM_HERE, cr::BindOnce([]{
        CR_LOG(Info) << "Hello chromium.";
      }));

  ///cr::ThreadPoolInstance::Get()->CreateAndStartWithDefaultParams("tp");
  ///cr::ThreadPool::PostTask(CR_FROM_HERE, cr::BindOnce([]{
  ///  CR_LOG(Info) << "CurrentTID:" << cr::PlatformThread::CurrentId();
  ///}));

  auto io_buffer_pool = cr::MakeRefCounted<cr::IOBufferPool>(64, 100);
  cr::RefPtr<cr::IOBuffer> buffer1 = io_buffer_pool->GetBuffer();
  cr::RefPtr<cr::IOBuffer> buffer2 = io_buffer_pool->GetBuffer();
  cr::RefPtr<cr::IOBuffer> buffer3 = io_buffer_pool->GetBuffer();
  cr::RefPtr<cr::IOBuffer> buffer4 = io_buffer_pool->GetBuffer();

  cr::RunLoop run_loop;
  cr::RepeatingTimer timer(
      CR_FROM_HERE, cr::TimeDelta::FromSeconds(1),
      cr::BindRepeating([](cr::RunLoop* run_loop) { 
        static int count = 0;
        CR_LOG(Info) << "Hello chromium(" << count++ << ").";

        if (count == 50)
          run_loop->Quit();
      }, cr::Unretained(&run_loop))
  );
  timer.Reset();
  run_loop.Run(CR_FROM_HERE);

  ///cr::ThreadPoolInstance::Get()->Shutdown();
  ///cr::ThreadPoolInstance::Get()->JoinForTesting();
  ///cr::ThreadPoolInstance::Set(nullptr);
  return 0;
}