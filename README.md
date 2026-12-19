# vi-log

header-only logging library for C17/C23 projects, inspired by [stb](https://github.com/nothings/stb).

## requirements

- **compiler:** GCC or Clang with `-std=gnu17` or `-std=gnu23`
- **platform:** Linux / POSIX (`open_memstream`, `localtime_r`, `clock_gettime`, optional `<syslog.h>`, `<pthread.h>`, and `<argp.h>`)

## structure

```text
vi-log/
├── vi-log.h                    # core declarations, auto-config, logging macros & implementation
├── vi-log-common.h             # log level constants (`LOG_LEVEL_*`) & format token macros (`LOG_FMT*`)
└── vi-log-config-template.h    # documented template for compile-time configuration macros (`VI_LOG_CFG_*`)
```

## features

| | |
| -- | -- |
| **zero required external dependencies** | builds standalone against standard C / POSIX libraries (auto-integrates with [`<vi-lib/vi-lib.h>`](https://gitlab.com/vacuum-infinitum/vi-lib) if present) |
| **compile-time auto-configuration** | configures via `-DVI_LOG_CFG_*` flags or auto-included `vi-log-config.h` (`VI_LOG_CONFIG_LOCAL`) |
| **zero-overhead call stripping** | `Log<lvl>(...)` calls above `VI_LOG_CFG_LEVEL_LIMIT` collapse to `discard(...)` without triggering unused-variable warnings |
| **built-in & custom agents** | ships with configurable `stderr` and `syslog` sinks plus `log_agent_add(...)` for custom sinks |
| **optional thread-safety & lifecycle hooks** | built-in `pthread_mutex_t` locking (`VI_LOG_CFG_MUTEX_PTHREAD`) and ELF `__constructor`/`__destructor` auto-init (`VI_LOG_CFG_INITFINI_ARRAY`) |
| **optional `<argp.h>` integration** | drop-in `--log-level` and `--log-quiet` CLI option parser (`VI_LOG_CFG_MISC_ARGP`) |

## usage

0. easiest way to start is to clone (or copy) this repository into your project source tree, e.g. `src/vi-log` or `src/third_party/vi-log`
1. add `vi-log`'s parent directory to your include paths (`-I...`)
2. *(optional)* copy `vi-log-config-template.h` to `vi-log-config.h` in your include path (or pass `-DVI_LOG_CFG_*` flags) to configure agents, levels, and output format
3. define `VI_LOG_IMPLEMENTATION` (or `VI_LIB_IMPLEMENTATION`) in **exactly one** `.c` translation unit before including `<vi-log/vi-log.h>`
4. initialize via `log_init(...)` (or enable `VI_LOG_CFG_INITFINI_ARRAY`) and log with `LogE` / `LogW` / `LogI` / `LogD` / `LogT`
5. ???
6. profit

## example

minimal setup using an auto-included `vi-log-config.h` with the `stderr` agent and compile-time level stripping:

```c
/* vi-log-config.h (auto-discovered via __has_include) */
#ifndef __VI_LOG_CONFIG_H
#define __VI_LOG_CONFIG_H

#define VI_LOG_CFG_LEVEL        LOG_LEVEL_WRN /* initial runtime log level */
#define VI_LOG_CFG_LEVEL_LIMIT  LOG_LEVEL_INF /* compile-time ceiling (LogD/LogT stripped) */
#define VI_LOG_CFG_AGENT_STDERR 1             /* enable built-in stderr agent */

#endif // __VI_LOG_CONFIG_H
```

```c
/* main.c */
#define VI_LOG_IMPLEMENTATION
#include <vi-log/vi-log.h>

int
main(int argc, char **argv)
{
  /* 1. initialize logger (or automate via VI_LOG_CFG_INITFINI_ARRAY) */
  log_init(argv[0], nullptr);

  /* 2. log messages (LogE/LogW emitted; LogI filtered at runtime) */
  if (argc < 2) {
    LogE("expected at least one argument");
    log_fini();
    return 1;
  }

  if (argc > 2)
    LogW("got too many arguments, only the first will be used");

  LogI("hello %s? (suppressed while level is WRN)", argv[1]);

  /* stripped at compile time because LOG_LEVEL_DBG/TRC > VI_LOG_CFG_LEVEL_LIMIT */
  LogD("debug value: %d", 42);
  LogT("sizeof(int): %zu", sizeof(int));

  /* 3. adjust runtime level up to VI_LOG_CFG_LEVEL_LIMIT */
  log_level_set(LOG_LEVEL_INF);
  LogI("hello %s!", argv[1]);

  /* ignored because LOG_LEVEL_TRC exceeds VI_LOG_CFG_LEVEL_LIMIT */
  log_level_set(LOG_LEVEL_TRC);

  /* 4. mute all output, after this call any Log* calls will be ignored */
  log_quiet_set(true);

  /* 5. clean up */
  log_fini();
  return 0;
}
```

## configuration macros

all macros are documented in [`vi-log-config-template.h`](./vi-log-config-template.h) and can be set via `vi-log-config.h` or `-D` flags:

```c
#define VI_LOG_IMPLEMENTATION            // instantiate function definitions (or define VI_LIB_IMPLEMENTATION)
#define VI_LOG_CONFIG_LOCAL "custom.h"   // override default "vi-log-config.h" auto-include path

#define VI_LOG_CFG_LEVEL                 // initial runtime log level (default: DBG in debug, ERR when NDEBUG)
#define VI_LOG_CFG_LEVEL_LIMIT           // max allowed level; strips calls above limit (default: LOG_LEVEL_TRC)
#define VI_LOG_CFG_AGENT_STDERR          // enable built-in stderr agent (1/0)
#define VI_LOG_CFG_AGENT_STDERR_FORMAT   // custom LOG_FMTARR(...) format for stderr output
#define VI_LOG_CFG_AGENT_SYSLOG          // enable built-in <syslog.h> agent (1/0)
#define VI_LOG_CFG_AGENTS_EXT_COUNT      // extra slots for custom agents via log_agent_add()
#define VI_LOG_CFG_MUTEX_PTHREAD         // enable built-in pthread_mutex_t synchronization (1/0)
#define VI_LOG_CFG_INITFINI_ARRAY        // auto-run log_init/log_fini via ELF constructor/destructor (1/0)
#define VI_LOG_CFG_MISC                  // enable all misc helpers (LogErrno, LogSigno, log_argp) (1/0)
```

## license

[MIT](./LICENSE)
