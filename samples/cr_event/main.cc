#include "cr_base/logging/logging.h"
#include "cr_base/at_exit.h"
#include "cr_base/functional/bind.h"
#include "cr_base/functional/callback.h"
#include "cr_base/compiler_platform.h"

#include "cr_event/run_loop.h"
#include "cr_event/current_thread.h"
#include "cr_event/single_thread_task_executor.h"
#include "cr_event/sequenced_task_runner_handle.h"
#include "cr_event/timer/timer.h"

#if defined(_MSC_VER)
#pragma comment(lib, "winmm")
#pragma comment(lib, "shlwapi")
#pragma comment(lib, "version")
#pragma comment(lib, "userenv")
#endif

#if defined(MINI_CHROMIUM_OS_APPLE)
#include "cr_base/platform/apple/scoped_nsautorelease_pool.h"
#endif

int main(int argc, const char* argv[]) {
#if defined(MINI_CHROMIUM_OS_APPLE)
  cr::apple::ScopedNSAutoreleasePool auto_release;
#endif

  cr::logging::Config& config = CR_DEFAULT_LOGGING_CONFIG;
  config.logging_dest = cr::logging::LOG_TO_STDERR;
  config.enable_timedate = true;
  config.enable_tickcount = false;
  cr::logging::InitializeConfig(config);

  cr::AtExitManager at_exit;

  cr::SingleThreadTaskExecutor task_executor(cr::MessagePumpType::IO);
  cr::SequencedTaskRunnerHandle::Get()->PostTask(
      CR_FROM_HERE, cr::BindOnce([]{
        CR_LOG(Info) << "Hello chromium.";
      }));

  cr::RepeatingTimer timer;
  timer.Start(
      CR_FROM_HERE, cr::TimeDelta::FromSeconds(1),
      cr::BindRepeating([] { 
        static int count = 0;
        CR_LOG(Info) << "Hello chromium(" << count++ << ").";
      })
  );

  cr::RunLoop run_loop;
  run_loop.Run(CR_FROM_HERE);
  return 0;
}