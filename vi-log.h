// ----------------------------------------------------------------------------
// vi-log.h - v1.0.0 - https://gitlab.com/vacuum-infinitum/vi-log
//
// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Part of a header-only library for logging.
//
// GENERAL INFO:
//  This library uses two mechanics to work:
//
//  1. STB-like implementation (https://github.com/nothings/stb):
//     Header file contains both declarations and definitions.
//
//     Declarations are accessible at all times just by including
//     this header.
//
//     Definitions are guarded by the preprocessor condition:
//       #if defined(VI_LIB_IMPLEMENTATION) || defined(VI_LOG_IMPLEMENTATION)
//
//     Which means that using this library requires "generating" library
//     implementation in one of the source files (*.c) like so:
//       #define VI_LOG_IMPLEMENTATION
//       #include <vi-log.h>
//
//  2. Auto-configuration:
//     Header-only nature of this library opens possibility
//     for compile-time configuration via feature-test-macros.
//
//     To exploit this mechanic user needs to introduce
//     feature-test-macros before including this file.
//
//     There are many ways to do so, I'll describe some of them:
//     1) During compilation:
//       gcc main.c -o main -DVI_LOG_CFG_LEVEL="LOG_LEVEL_INF"
//
//     2) Before inclusion of this file:
//       #define VI_LOG_CFG_LEVEL LOG_LEVEL_INF
//       #include <vi-log.h>
//
//     3) Auto-inclusion of a 'configuration' header while including this file:
//        This method has two ways of work:
//          a) Library checks existence of a header named "vi-log-config.h"
//             via `__has_include()` macro. And, if present, includes it
//             before configuration step in this header.
//
//          b) Library checks if `VI_LOG_CONFIG_LOCAL` macro is defined
//             and if it is includes it like so:
//               #include VI_LOG_CONFIG_LOCAL
//
//        Method 'b' takes priority over method 'a'.
//
// STRUCTURE:
//  1. vi-log.h
//     'Main' header with configuration, declarations and definitions.
//
//  2. vi-log-common.h
//     Contains common definitions that can be used
//     in a custom 'configuration' header and in the 'main' header.
//
//  3. vi-log-config-template.h
//     Contains all feature-test-macros definitions and their explanations
//     that can be used to configure library.
//
// USAGE:
//  1. Copy vi-log.h and vi-log-common.h in a desirable place
//     where your compiler can find them.
//
//  2. Provide feature-test-macros for auto-configuration using
//     one of the methods mentioned above.
//
//  3. Include vi-log.h and "generate" it's implementation
//     in one of the *.c files.
//
//  4. Setup logging agents:
//     1) Manually add custom agents using runtime function:
//        `log_agent_add()`
//
//     2) Automagically add out-of-the-box agents using feature macros:
//        `VI_LOG_CFG_AGENT_STDERR` and/or `VI_LOG_CFG_AGENT_SYSLOG`
//
//  5. Initialize library:
//     1) Manually using runtime function:
//        `log_init()`
//
//     2) Automagically using feature macro:
//        `VI_LOG_CFG_INITFINI_ARRAY`
//
//  6. Use vi-log.h throughout your project:
//     1) With direct function calls:
//        `log_exec()`
//        `log_vexec()`
//
//     2) With helper macros:
//        `Log<lvl>()`
//
// NOTE_1: step 2 is optional.
//  But logger has no agents to work with by default. And if you decided
//  that no out-of-the-box agents can solve your problem, you need to provide
//  at least one custom-made via `log_agent_add()`.
//  There's a maximum count of 4 agents for this case, that can be overwritten
//  by VI_LOG_CFG_AGENTS_EXT_COUNT feature-macro.
//
// ----------------------------------------------------------------------------

#ifndef __VI_LOG_H
#define __VI_LOG_H

// if vi-log is used with vi-lib ensure that vi-lib.h is included first

#define __vi_log_vi_lib_header <vi-lib/vi-lib.h>

#ifdef __has_include
# if __has_include(__vi_log_vi_lib_header)
#   include __vi_log_vi_lib_header
# endif
#endif

#if 1  //>> configuration

#include "vi-log-common.h"

#define VI_LOG_CONFIG_LOCAL_DEFAULT "vi-log-config.h"

#define HAVE_VI_LOG_CONFIG_LOCAL_DEFAULT 0
#ifdef __has_include
# if __has_include(VI_LOG_CONFIG_LOCAL_DEFAULT)
#   undef  HAVE_VI_LOG_CONFIG_LOCAL_DEFAULT
#   define HAVE_VI_LOG_CONFIG_LOCAL_DEFAULT 1
# endif
#endif

#define USE_VI_LOG_CONFIG_TYPE 0
#ifdef VI_LOG_CONFIG_LOCAL
# include VI_LOG_CONFIG_LOCAL
# undef  USE_VI_LOG_CONFIG_TYPE
# define USE_VI_LOG_CONFIG_TYPE 1
#elif HAVE_VI_LOG_CONFIG_LOCAL_DEFAULT
# include VI_LOG_CONFIG_LOCAL_DEFAULT
# undef  USE_VI_LOG_CONFIG_TYPE
# define USE_VI_LOG_CONFIG_TYPE 2
#endif

#ifdef VI_LOG_CFG_LEVEL
# if (LOG_LEVEL_OFF > VI_LOG_CFG_LEVEL) || (VI_LOG_CFG_LEVEL > LOG_LEVEL_TRC)
#   error "Provided VI_LOG_CFG_LEVEL is OOB [LOG_LEVEL_OFF..LOG_LEVEL_TRC]"
# else
#   define USE_VI_LOG_LEVEL VI_LOG_CFG_LEVEL
# endif
#else
# ifdef NDEBUG
#   define USE_VI_LOG_LEVEL LOG_LEVEL_ERR
# else
#   define USE_VI_LOG_LEVEL LOG_LEVEL_DBG
# endif
#endif

#ifdef VI_LOG_CFG_LEVEL_LIMIT
# if (LOG_LEVEL_OFF > VI_LOG_CFG_LEVEL_LIMIT) || (VI_LOG_CFG_LEVEL_LIMIT > LOG_LEVEL_TRC)
#   error "Provided VI_LOG_CFG_LEVEL_LIMIT is OOB [LOG_LEVEL_OFF..LOG_LEVEL_TRC]"
# else
#   define USE_VI_LOG_LEVEL_LIMIT VI_LOG_CFG_LEVEL_LIMIT
# endif
#else
# define USE_VI_LOG_LEVEL_LIMIT LOG_LEVEL_TRC
#endif

#if (USE_VI_LOG_LEVEL > USE_VI_LOG_LEVEL_LIMIT)
# error "USE_VI_LOG_LEVEL can't be greater than USE_VI_LOG_LEVEL_LIMIT"
#endif

#if defined(VI_LOG_CFG_AGENT_STDERR) && (VI_LOG_CFG_AGENT_STDERR)
# define USE_VI_LOG_AGENT_STDERR 1
#else
# define USE_VI_LOG_AGENT_STDERR 0
#endif

#if defined(VI_LOG_CFG_AGENT_SYSLOG) && (VI_LOG_CFG_AGENT_SYSLOG)
# define USE_VI_LOG_AGENT_SYSLOG 1
#else
# define USE_VI_LOG_AGENT_SYSLOG 0
#endif

#define USE_VI_LOG_AGENTS_LIB_COUNT (USE_VI_LOG_AGENT_STDERR + USE_VI_LOG_AGENT_SYSLOG)

#if defined(VI_LOG_CFG_AGENTS_EXT_COUNT) && (VI_LOG_CFG_AGENTS_EXT_COUNT > 0)
# define USE_VI_LOG_AGENTS_COUNT (USE_VI_LOG_AGENTS_LIB_COUNT + VI_LOG_CFG_AGENTS_EXT_COUNT)
#else
# if USE_VI_LOG_AGENTS_LIB_COUNT
#   define USE_VI_LOG_AGENTS_COUNT (USE_VI_LOG_AGENTS_LIB_COUNT)
# else
#   define USE_VI_LOG_AGENTS_COUNT (4)
#endif
#endif

#if defined(VI_LOG_CFG_MUTEX_PTHREAD) && (VI_LOG_CFG_MUTEX_PTHREAD)
# define USE_VI_LOG_MUTEX_PTHREAD 1
#else
# define USE_VI_LOG_MUTEX_PTHREAD 0
#endif

#if defined(VI_LOG_CFG_INITFINI_ARRAY) && (VI_LOG_CFG_INITFINI_ARRAY)
# define USE_VI_LOG_INITFINI_ARRAY 1
#else
# define USE_VI_LOG_INITFINI_ARRAY 0
#endif

#if USE_VI_LOG_AGENT_STDERR
# ifdef VI_LOG_CFG_AGENT_STDERR_FORMAT
#   define USE_VI_LOG_AGENT_STDERR_FORMAT VI_LOG_CFG_AGENT_STDERR_FORMAT
# else
#   define USE_VI_LOG_AGENT_STDERR_FORMAT \
      LOG_FMTARR_LINE(                    \
        LOG_FMTSYM_MESSAGE_TIME,          \
        ' ',                              \
        LOG_FMTSYM_MESSAGE_LEVEL_STR,     \
        ' ',                              \
        LOG_FMTSYM_PROCESS_NAME,          \
        '[',                              \
        LOG_FMTSYM_PROCESS_ID,            \
        ']',                              \
        ':',                              \
        ' ',                              \
        '[',                              \
        LOG_FMTSYM_SOURCE_FILE_NAME,      \
        ':',                              \
        LOG_FMTSYM_SOURCE_FILE_LINE,      \
        ']',                              \
        ':',                              \
        ' ',                              \
        LOG_FMTSYM_MESSAGE_CONTENT        \
      )
# endif
#endif

#if USE_VI_LOG_AGENT_SYSLOG
# ifdef VI_LOG_CFG_AGENT_SYSLOG_OPTIONS
#   define USE_VI_LOG_AGENT_SYSLOG_OPTIONS (VI_LOG_CFG_AGENT_SYSLOG_OPTIONS)
# else
#   define USE_VI_LOG_AGENT_SYSLOG_OPTIONS (LOG_PID | LOG_NDELAY | (USE_VI_LOG_AGENT_STDERR ? 0 : LOG_PERROR))
# endif
# ifdef VI_LOG_CFG_AGENT_SYSLOG_FACILITY
#   define USE_VI_LOG_AGENT_SYSLOG_FACILITY VI_LOG_CFG_AGENT_SYSLOG_FACILITY
# else
#   define USE_VI_LOG_AGENT_SYSLOG_FACILITY LOG_USER
# endif
#endif

#ifdef VI_LOG_CFG_FMTSYM_MESSAGE_TIME_FORMAT
# define USE_VI_LOG_FMTSYM_MESSAGE_TIME_FORMAT VI_LOG_CFG_FMTSYM_MESSAGE_TIME_FORMAT
#else
# define USE_VI_LOG_FMTSYM_MESSAGE_TIME_FORMAT "%h %e %T"
#endif

#if defined(VI_LOG_CFG_MISC) && (VI_LOG_CFG_MISC)
# define USE_VI_LOG_MISC 1
#else
# define USE_VI_LOG_MISC 0
#endif

#if USE_VI_LOG_MISC || (defined(VI_LOG_CFG_MISC_MACROS) && (VI_LOG_CFG_MISC_MACROS))
# define USE_VI_LOG_MISC_MACROS 1
#else
# define USE_VI_LOG_MISC_MACROS 0
#endif

#if USE_VI_LOG_MISC || (defined(VI_LOG_CFG_MISC_ARGP) && (VI_LOG_CFG_MISC_ARGP))
# define USE_VI_LOG_MISC_ARGP 1
#else
# define USE_VI_LOG_MISC_ARGP 0
#endif

#endif //<< configuration
#if 1  //>> vi-lib parts for standalone use

#ifndef always_inline
#define always_inline                   inline __attribute__((__always_inline__))
#endif

#ifndef gnu_inline
#define gnu_inline                      __attribute__((__gnu_inline__))
#endif

#ifndef extern_inline
#define extern_inline                   extern inline gnu_inline
#endif

#ifndef __attr_const
#define __attr_const                    __attribute__((__const__))
#endif

#if (__STDC_VERSION__ <= 201710L) && !defined(nullptr)
# define nullptr NULL
#endif

#ifndef discard
static always_inline void
__discard(int x, ...)
{ (void)(x); }

#define discard(...) __discard(0, __VA_ARGS__)
#endif

#ifndef bool2s
#define bool2s(x) ((x) ? "true" : "false")
#endif

#ifndef __STRFY
#define __STRFY(x) #x
#endif

#ifndef STRFY
#define STRFY(x) __STRFY(x)
#endif

#endif //<< vi-lib parts for standalone use
#if 1  //>> declarations

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdbool.h>
#include <time.h>

typedef uint32_t log_level;

struct log_config {
  log_level level;
  bool      quiet;
  bool      no_stderr_agent;
  bool      no_syslog_agent;
  bool      no_pthread_mutex;
};

static always_inline struct log_config
log_config_default(void)
{
  return (struct log_config) {
    .level            = USE_VI_LOG_LEVEL,
    .quiet            = false,
    .no_stderr_agent  = false,
    .no_syslog_agent  = false,
    .no_pthread_mutex = false
  };
}

struct log_mutex {
  void  *user;
  int  (*lock)   (void *user);
  int  (*unlock) (void *user);
};

struct log_process_info {
  int         id;
  char const *name;
};

struct log_source_location {
  char const *file_name;
  int         file_line;
  char const *function_name;
};

static always_inline struct log_source_location
__log_source_location(char const *file,
                      int         file_line,
                      char const *function_name)
{
  char const *slash = __builtin_strrchr(file, '/');
  return (struct log_source_location) {
    .file_name     = slash ? slash + 1 : file,
    .file_line     = file_line,
    .function_name = function_name
  };
}

#define log_source_location() \
  __log_source_location(__FILE__, __LINE__, __FUNCTION__)

struct log_message {
  time_t           time;
  log_level        level;
  char      const *format;
  va_list         *arguments;
};

struct log_query {
  struct log_process_info    const *process_info;
  struct log_source_location const *source_location;
  struct log_message                message;
};

struct log_agent {
  void  *user;
  void (*init) (void *user, struct log_process_info const *process_info);
  void (*exec) (void *user, struct log_query        const *query);
  void (*fini) (void *user);
};

int
log_init(char const *pexec, struct log_config const *config);

void
log_fini(void);

int
log_vexec(struct log_source_location        source_location,
          log_level                         level,
          char                       const *format,
          va_list                           arguments)
  __attribute__((__format__(printf, 3, 0)));

int
log_exec(struct log_source_location        source_location,
         log_level                         level,
         char                       const *format,
         ...)
  __attribute__((__format__(printf, 3, 4)));

int
log_agent_add(struct log_agent const *agent);

int
log_mutex_set(struct log_mutex const *mutex);

extern_inline log_level
log_level_limit(void)
  __attr_const;

log_level
log_level_current(void);

int
log_level_set(log_level level);

bool
log_quiet(void);

void
log_quiet_set(bool quiet);

bool
log_ready(void);

#if USE_VI_LOG_MISC_ARGP

struct argp;

struct argp *
log_argp(void);

#endif // USE_VI_LOG_MISC_ARGP

#ifndef NDEBUG
void
log_config_dump(void);
#else
#define log_config_dump() ((void)0)
#endif

#endif //<< declarations
#if 1  //>> macro-interface

#define Log(level, format, ...) \
  log_exec(log_source_location(), level, format, ##__VA_ARGS__)

#if LOG_LEVEL_ERR <= USE_VI_LOG_LEVEL_LIMIT
# define LogE(format, ...) Log(LOG_LEVEL_ERR, format, ##__VA_ARGS__)
#else
# define LogE(...)         discard(__VA_ARGS__)
#endif
#if LOG_LEVEL_WRN <= USE_VI_LOG_LEVEL_LIMIT
# define LogW(format, ...) Log(LOG_LEVEL_WRN, format, ##__VA_ARGS__)
#else
# define LogW(...)         discard(__VA_ARGS__)
#endif
#if LOG_LEVEL_INF <= USE_VI_LOG_LEVEL_LIMIT
# define LogI(format, ...) Log(LOG_LEVEL_INF, format, ##__VA_ARGS__)
#else
# define LogI(...)         discard(__VA_ARGS__)
#endif
#if LOG_LEVEL_DBG <= USE_VI_LOG_LEVEL_LIMIT
# define LogD(format, ...) Log(LOG_LEVEL_DBG, format, ##__VA_ARGS__)
#else
# define LogD(...)         discard(__VA_ARGS__)
#endif
#if LOG_LEVEL_TRC <= USE_VI_LOG_LEVEL_LIMIT
# define LogT(format, ...) Log(LOG_LEVEL_TRC, format, ##__VA_ARGS__)
#else
# define LogT(...)         discard(__VA_ARGS__)
#endif

#if USE_VI_LOG_MISC_MACROS
#include <string.h>
#include <errno.h>
#include <signal.h>

#define LogErrno(format, err, ...)        \
  LogE(format ": %s (%d)", ##__VA_ARGS__, \
       strerror((int)(err)), (int)(err))

#define LogSigno(format, sig, ...)        \
  LogE(format ": %s (%d)", ##__VA_ARGS__, \
       strsignal((int)(sig)), (int)(sig))

#endif // USE_VI_LOG_MISC_MACROS

#endif //<< macro-interface
#if 1  //>> implementation

#if defined(VI_LIB_IMPLEMENTATION) || defined(VI_LOG_IMPLEMENTATION)

#include <string.h>
#include <unistd.h> /* getpid() */
#include <assert.h>
#include <stdatomic.h>

#define __LOG_LEVEL_OFF_S "off"
#define __LOG_LEVEL_ERR_S "err"
#define __LOG_LEVEL_WRN_S "wrn"
#define __LOG_LEVEL_INF_S "inf"
#define __LOG_LEVEL_DBG_S "dbg"
#define __LOG_LEVEL_TRC_S "trc"

static char const * const __log_level2s_lut[] = {
  [LOG_LEVEL_OFF] = __LOG_LEVEL_OFF_S,
  [LOG_LEVEL_ERR] = __LOG_LEVEL_ERR_S,
  [LOG_LEVEL_WRN] = __LOG_LEVEL_WRN_S,
  [LOG_LEVEL_INF] = __LOG_LEVEL_INF_S,
  [LOG_LEVEL_DBG] = __LOG_LEVEL_DBG_S,
  [LOG_LEVEL_TRC] = __LOG_LEVEL_TRC_S,
};

static always_inline size_t
__log_level2s_lut_size(void)
{
  return sizeof(__log_level2s_lut) / sizeof(*__log_level2s_lut);
}

static always_inline char const *
__log_level2s(log_level level)
{
  assert(level < __log_level2s_lut_size());
  return __log_level2s_lut[level];
}

static int
__s2log_level(char const *str, log_level *level)
{
  size_t i;

  assert(str);
  assert(level);

  for (i = 0; i < __log_level2s_lut_size(); ++i) {
    if (!strcmp(str, __log_level2s_lut[i])) {
      *level = (log_level)(i);
      return 0;
    }
  }

  return -EINVAL;
}

#if USE_VI_LOG_AGENT_STDERR
#include <stdlib.h>
#include <stdio.h>
#include <stdio_ext.h>
#include <time.h>
#include <locale.h>

typedef void (* __log_format_fn)(FILE *, struct log_query const *);

static inline void
__log_format_process_info_id(FILE *stream, struct log_query const *query)
{
  fprintf(stream, "%d", query->process_info->id);
}

static inline void
__log_format_process_info_name(FILE *stream, struct log_query const *query)
{
  fputs(query->process_info->name, stream);
}

static inline void
__log_format_source_location_file_name(FILE *stream, struct log_query const *query)
{
  fputs(query->source_location->file_name, stream);
}

static inline void
__log_format_source_location_file_line(FILE *stream, struct log_query const *query)
{
  fprintf(stream, "%04d", query->source_location->file_line);
}

static inline void
__log_format_source_location_function_name(FILE *stream, struct log_query const *query)
{
  fputs(query->source_location->function_name, stream);
}

static inline void
__log_format_message_time(FILE *stream, struct log_query const *query)
{
  struct tm message_time_tm;
  char      buf[64];
  size_t    len;

  if (!localtime_r(&query->message.time, &message_time_tm))
    return;

  len = strftime(buf, sizeof(buf),
                 USE_VI_LOG_FMTSYM_MESSAGE_TIME_FORMAT,
                 &message_time_tm);
  if (len > 0)
    fwrite(buf, sizeof(*buf), len, stream);
}

static inline void
__log_format_message_level_num(FILE *stream, struct log_query const *query)
{
  fprintf(stream, "%u", query->message.level);
}

static inline void
__log_format_message_level_str(FILE *stream, struct log_query const *query)
{
  fputs(__log_level2s(query->message.level), stream);
}

static inline void
__log_format_message_content(FILE *stream, struct log_query const *query)
{
  vfprintf(stream, query->message.format, *query->message.arguments);
}

static always_inline __log_format_fn
__log_format_by_sym(int sym)
{
  static __log_format_fn lookup[] = {
    [LOG_FMTSYM2IDX(LOG_FMTSYM_PROCESS_ID)]           = &__log_format_process_info_id,
    [LOG_FMTSYM2IDX(LOG_FMTSYM_PROCESS_NAME)]         = &__log_format_process_info_name,
    [LOG_FMTSYM2IDX(LOG_FMTSYM_SOURCE_FILE_NAME)]     = &__log_format_source_location_file_name,
    [LOG_FMTSYM2IDX(LOG_FMTSYM_SOURCE_FILE_LINE)]     = &__log_format_source_location_file_line,
    [LOG_FMTSYM2IDX(LOG_FMTSYM_SOURCE_FUNCTION_NAME)] = &__log_format_source_location_function_name,
    [LOG_FMTSYM2IDX(LOG_FMTSYM_MESSAGE_TIME)]         = &__log_format_message_time,
    [LOG_FMTSYM2IDX(LOG_FMTSYM_MESSAGE_LEVEL_NUM)]    = &__log_format_message_level_num,
    [LOG_FMTSYM2IDX(LOG_FMTSYM_MESSAGE_LEVEL_STR)]    = &__log_format_message_level_str,
    [LOG_FMTSYM2IDX(LOG_FMTSYM_MESSAGE_CONTENT)]      = &__log_format_message_content,
  };

  assert(sym >= LOG_FMTSYM_OFF
      && sym <  LOG_FMTSYM_END);
  return lookup[LOG_FMTSYM2IDX(sym)];
}

static int __log_agent_stderr_format[] = USE_VI_LOG_AGENT_STDERR_FORMAT;

static always_inline size_t
__log_agent_stderr_format_size(void)
{
  return sizeof(__log_agent_stderr_format) / sizeof(*__log_agent_stderr_format);
}

static always_inline int
__log_agent_stderr_format_symbol(size_t index)
{
  assert(index < __log_agent_stderr_format_size());
  return __log_agent_stderr_format[index];
}

static void
__log_agent_stderr_exec(void *user, struct log_query const *query)
{
  char   *query_str;
  size_t  query_str_sz;
  FILE   *query_stream;
  size_t  index;

  discard(user);

  query_str    = nullptr;
  query_str_sz = 0;
  query_stream = open_memstream(&query_str, &query_str_sz);
  if (!query_stream)
    return;

  __fsetlocking(query_stream, FSETLOCKING_BYCALLER);
  for (index = 0; index < __log_agent_stderr_format_size(); ++index) {
    int sym = __log_agent_stderr_format_symbol(index);

    if (sym >= 0
     && sym <  LOG_FMTSYM_OFF) {
      fputc(sym, query_stream);
      continue;
    }

    if (sym >= LOG_FMTSYM_OFF
     && sym <  LOG_FMTSYM_END) {
      __log_format_by_sym(sym)(query_stream, query);
      continue;
    }
  }
  fclose(query_stream);
  fwrite(query_str, sizeof(*query_str), query_str_sz, stderr);
  free(query_str);
}

static struct log_agent __log_agent_stderr = {
  .exec = &__log_agent_stderr_exec,
};

#endif // USE_VI_LOG_AGENT_STDERR

#if USE_VI_LOG_AGENT_SYSLOG
#include <syslog.h>

static void
__log_agent_syslog_init(void *user, struct log_process_info const *process_info)
{
  discard(user);

  openlog(process_info->name, USE_VI_LOG_AGENT_SYSLOG_OPTIONS, USE_VI_LOG_AGENT_SYSLOG_FACILITY);
}

static void
__log_agent_syslog_exec(void *user, struct log_query const *query)
{
  discard(user);

  int priority;
  switch (query->message.level) {
    case LOG_LEVEL_ERR: priority = LOG_ERR;     break;
    case LOG_LEVEL_WRN: priority = LOG_WARNING; break;
    case LOG_LEVEL_INF: priority = LOG_INFO;    break;
    case LOG_LEVEL_DBG: priority = LOG_DEBUG;   break;
    case LOG_LEVEL_TRC: priority = LOG_DEBUG;   break;
    default:            priority = -1;          break;
  }
  if (priority < 0)
    return;

  vsyslog(priority, query->message.format, *query->message.arguments);
}

static void
__log_agent_syslog_fini(void *user)
{
  discard(user);

  closelog();
}

static struct log_agent __log_agent_syslog = {
  .init = &__log_agent_syslog_init,
  .exec = &__log_agent_syslog_exec,
  .fini = &__log_agent_syslog_fini,
};

#endif // USE_VI_LOG_AGENT_SYSLOG

#if USE_VI_LOG_MUTEX_PTHREAD
#include <pthread.h>

struct log_mutex_pthread_data {
  pthread_mutex_t mutex;
};

static inline int
__log_mutex_pthread_lock(void *user)
{
  int rc = pthread_mutex_lock(&((struct log_mutex_pthread_data *)(user))->mutex);
  if (rc != 0)
    return -rc;

  return 0;
}

static inline int
__log_mutex_pthread_unlock(void *user)
{
  int rc = pthread_mutex_unlock(&((struct log_mutex_pthread_data *)(user))->mutex);
  if (rc != 0)
    return -rc;

  return 0;
}

static struct log_mutex_pthread_data __log_mutex_pthread_data = {
  .mutex = PTHREAD_MUTEX_INITIALIZER,
};
static struct log_mutex __log_mutex_pthread = {
  .user   = &__log_mutex_pthread_data,
  .lock   = &__log_mutex_pthread_lock,
  .unlock = &__log_mutex_pthread_unlock
};

#endif // USE_VI_LOG_MUTEX_PTHREAD

struct log_state {
  struct log_process_info        process_info;
  struct log_mutex        const *mutex;
  struct log_agent        const *agents[USE_VI_LOG_AGENTS_COUNT];
  _Atomic(log_level)             level;
  atomic_bool                    quiet;
  atomic_bool                    ready;
  atomic_bool                    locked;
};

static struct log_state __log_state;

static int
__log_state_mutex_lock(void)
{
  struct log_mutex const *mutex = __log_state.mutex;

  if (!mutex || !mutex->lock)
    return 0;

  return mutex->lock(mutex->user);
}

static int
__log_state_mutex_unlock(void)
{
  struct log_mutex const *mutex = __log_state.mutex;

  if (!mutex || !mutex->unlock)
    return 0;

  return mutex->unlock(mutex->user);
}

static always_inline size_t
__log_state_agents_count(void)
{
  return sizeof(__log_state.agents) / sizeof(*__log_state.agents);
}

static always_inline struct log_agent const *
__log_state_agent(size_t index)
{
  assert(index < __log_state_agents_count());
  return __log_state.agents[index];
}

static int
__log_state_init(char const *pexec, struct log_config const *config)
{
  struct log_state              *state = &__log_state;
  struct log_process_info       *pinfo = &state->process_info;
  size_t                         index;
  struct log_agent        const *agent;

  if (state->ready)
    return 1;

  pinfo->id   = getpid();
  pinfo->name = pexec ? strrchr(pexec, '/') : nullptr;
  pinfo->name = pinfo->name ? (pinfo->name + 1) : (pexec ? pexec : "");

  state->quiet = config->quiet;
  state->level = config->level;

#if USE_VI_LOG_AGENT_STDERR
  if (!config->no_stderr_agent)
    log_agent_add(&__log_agent_stderr);
#endif
#if USE_VI_LOG_AGENT_SYSLOG
  if (!config->no_syslog_agent)
    log_agent_add(&__log_agent_syslog);
#endif
#if USE_VI_LOG_MUTEX_PTHREAD
  if (!config->no_pthread_mutex && !state->mutex)
    log_mutex_set(&__log_mutex_pthread);
#endif

  for (index = 0; index < __log_state_agents_count(); ++index) {
    agent = __log_state_agent(index);
    if (!agent || !agent->init)
      continue;

    agent->init(agent->user, pinfo);
  }

  state->ready = true;
  return 0;
}

static void
__log_state_fini(void)
{
  struct log_state *state = &__log_state;

  __log_state_mutex_lock();
  if (!atomic_exchange_explicit(&state->ready, false, memory_order_acq_rel)) {
    __log_state_mutex_unlock();
    return;
  }
  __log_state_mutex_unlock();

  for (size_t index = 0; index < __log_state_agents_count(); ++index) {
    struct log_agent const *agent = __log_state_agent(index);
    if (agent && agent->fini)
      agent->fini(agent->user);
  }

  memset(state, 0, sizeof(*state));
}

int
log_init(char const *pexec, struct log_config const *config)
{
  struct log_config config_default = log_config_default();
  return __log_state_init(pexec, config ?: &config_default);
}

void
log_fini(void)
{
  __log_state_fini();
}

#if USE_VI_LOG_INITFINI_ARRAY

static void
__attribute__((__constructor__))
__log_init_ctor(int argc, char **argv, char **envp)
{
  struct log_config  config = log_config_default();
  char              *pexec  = nullptr;

  discard(envp);

  if (argc && argv[0])
    pexec = argv[0];

  __log_state_init(pexec, &config);
}

static void
__attribute__((__destructor__))
__log_fini_dtor(void)
{
  __log_state_fini();
}

#endif // USE_VI_LOG_INITFINI_ARRAY

static inline time_t
__log_time(void)
{
  struct timespec ts;
  clock_gettime(CLOCK_REALTIME_COARSE, &ts);
  return ts.tv_sec;
}

static void
__log_vexec_core(struct log_source_location const *source_location,
                 log_level                         level,
                 char                       const *format,
                 va_list                           arguments)
{
  struct log_query        query;
  size_t                  index;
  struct log_agent const *agent;
  va_list                 arguments_copy;

  query.process_info    = &__log_state.process_info;
  query.source_location = source_location;
  query.message.time    = __log_time();
  query.message.level   = level;
  query.message.format  = format;

  __log_state_mutex_lock();
  for (index = 0; index < __log_state_agents_count(); ++index) {
    agent = __log_state_agent(index);
    if (!agent || !agent->exec)
      continue;

    va_copy(arguments_copy, arguments);
    query.message.arguments = &arguments_copy;
    agent->exec(agent->user, &query);
    va_end(arguments_copy);
  }
  __log_state_mutex_unlock();
}

int
log_vexec(struct log_source_location        source_location,
          log_level                         level,
          char                       const *format,
          va_list                           arguments)
{
  if (!__log_state.ready)
    return -1;

  if (__log_state.level < level
   || __log_state.quiet)
    return 1;

  __log_vexec_core(&source_location, level, format, arguments);
  return 0;
}

int
log_exec(struct log_source_location        source_location,
         log_level                         level,
         char                       const *format,
         ...)
{
  va_list arguments;

  if (!__log_state.ready)
    return -1;

  if (__log_state.level < level
   || __log_state.quiet)
    return 1;

  va_start(arguments, format);
  __log_vexec_core(&source_location, level, format, arguments);
  va_end(arguments);
  return 0;
}

int
log_agent_add(struct log_agent const *agent)
{
  if (!agent)
    return -EINVAL;

  __log_state_mutex_lock();
  for (size_t index = 0; index < __log_state_agents_count(); ++index) {
    struct log_agent const **slot = &__log_state.agents[index];
    if (*slot)
      continue;

    if (log_ready() && agent->init)
      agent->init(agent->user, &__log_state.process_info);

    *slot = agent;
    __log_state_mutex_unlock();
    return (int)(index);
  }
  __log_state_mutex_unlock();

  return -EBUSY;
}

int
log_mutex_set(struct log_mutex const *mutex)
{
  if (__log_state.ready)
    return -EBUSY;

  if (!mutex
   || !mutex->lock
   || !mutex->unlock)
    return -EINVAL;

  __log_state.mutex = mutex;
  return 0;
}

log_level
log_level_limit(void)
{
  return USE_VI_LOG_LEVEL_LIMIT;
}

log_level
log_level_current(void)
{
  return atomic_load_explicit(&__log_state.level, memory_order_relaxed);
}

int
log_level_set(log_level level)
{
  if (!(level <= log_level_limit()))
    return -ERANGE;

  atomic_store_explicit(&__log_state.level, level, memory_order_relaxed);
  return 0;
}

bool
log_quiet(void)
{
  return atomic_load_explicit(&__log_state.quiet, memory_order_relaxed);
}

void
log_quiet_set(bool quiet)
{
  atomic_store_explicit(&__log_state.quiet, quiet, memory_order_relaxed);
}

bool
log_ready(void)
{
  return atomic_load_explicit(&__log_state.ready, memory_order_acquire);
}

#if USE_VI_LOG_MISC_ARGP
#include <argp.h>
#include <ctype.h>
#include <inttypes.h>

#define __log_argp_key_level 'L'
#define __log_argp_key_quiet 'Q'

static int
__log_level_get_by_argp(char const *arg, log_level *level)
{
  if (!arg || !level)
    return -EINVAL;

  if (isalpha((unsigned char)(*arg)))
    return __s2log_level(arg, level);

  if (isdigit((unsigned char)(*arg)) || *arg == '-' || *arg == '+') {
    char      *end = nullptr;
    uintmax_t  tmp;

    errno = 0;
    tmp   = strtoumax(arg, &end, 0);
    if ((errno == ERANGE) || !(tmp <= log_level_limit()))
      return -ERANGE;
    if ((errno == EINVAL) || !(end && end != arg && *end == '\0'))
      return -EINVAL;

    *level = (log_level)(tmp);
    return 0;
  }

  return -EINVAL;
}

static int
__log_level_set_by_argp(char const *arg)
{
  log_level level;
  int       rc;

  rc = __log_level_get_by_argp(arg, &level);
  if (rc < 0)
    return rc;

  return log_level_set(level);
}

static error_t
__log_argp_parser(int key, char *arg, struct argp_state *state)
{
  struct log_config *config = nullptr;

  if (state->input)
    config = state->input;

  switch (key) {
    case __log_argp_key_level: {
      int rc = config
        ? __log_level_get_by_argp(arg, &config->level)
        : __log_level_set_by_argp(arg);
      if (rc < 0)
        argp_error(state,
          (rc == -EINVAL) ? "log-level value is not valid" :
          (rc == -ERANGE) ? "log-level value is out of range" :
                            "unknown log-level error");
    } break;

    case __log_argp_key_quiet: {
      if (config)
        config->quiet = true;
      else
        log_quiet_set(true);
    } break;

    default:
      return ARGP_ERR_UNKNOWN;
  }

  return 0;
}

struct argp *
log_argp(void)
{
  static struct argp_option options[] = {
    {
      "log-level", __log_argp_key_level, "<lvl>", 0,
      "Set log level ("
      __LOG_LEVEL_OFF_S "|" STRFY(LOG_LEVEL_OFF)
    #if LOG_LEVEL_ERR <= USE_VI_LOG_LEVEL_LIMIT
      ", " __LOG_LEVEL_ERR_S "|" STRFY(LOG_LEVEL_ERR)
    #endif
    #if LOG_LEVEL_WRN <= USE_VI_LOG_LEVEL_LIMIT
      ", " __LOG_LEVEL_WRN_S "|" STRFY(LOG_LEVEL_WRN)
    #endif
    #if LOG_LEVEL_INF <= USE_VI_LOG_LEVEL_LIMIT
      ", " __LOG_LEVEL_INF_S "|" STRFY(LOG_LEVEL_INF)
    #endif
    #if LOG_LEVEL_DBG <= USE_VI_LOG_LEVEL_LIMIT
      ", " __LOG_LEVEL_DBG_S "|" STRFY(LOG_LEVEL_DBG)
    #endif
    #if LOG_LEVEL_TRC <= USE_VI_LOG_LEVEL_LIMIT
      ", " __LOG_LEVEL_TRC_S "|" STRFY(LOG_LEVEL_TRC)
    #endif
      ").", 1
    },
    {
      "log-quiet", __log_argp_key_quiet, nullptr, 0,
      "Suppress all log output regardless of log level.", 2
    },
    { nullptr, 0, nullptr, 0, nullptr, 0 }
  };

  static struct argp argp = {
    .options = options,
    .parser  = __log_argp_parser,
  };
  return &argp;
}

#endif // USE_VI_LOG_MISC_ARGP

#ifndef NDEBUG
#include <stdio.h>

#if USE_VI_LOG_AGENT_STDERR

static always_inline char const *
__log_format_dsc_by_sym(int sym)
{
  static char const *lookup[] = {
    [LOG_FMTSYM2IDX(LOG_FMTSYM_PROCESS_ID)]           = "{proc-id}",
    [LOG_FMTSYM2IDX(LOG_FMTSYM_PROCESS_NAME)]         = "{proc-name}",
    [LOG_FMTSYM2IDX(LOG_FMTSYM_SOURCE_FILE_NAME)]     = "{file-name}",
    [LOG_FMTSYM2IDX(LOG_FMTSYM_SOURCE_FILE_LINE)]     = "{file-line}",
    [LOG_FMTSYM2IDX(LOG_FMTSYM_SOURCE_FUNCTION_NAME)] = "{func-name}",
    [LOG_FMTSYM2IDX(LOG_FMTSYM_MESSAGE_TIME)]         = "{time}",
    [LOG_FMTSYM2IDX(LOG_FMTSYM_MESSAGE_LEVEL_NUM)]    = "{lvl-num}",
    [LOG_FMTSYM2IDX(LOG_FMTSYM_MESSAGE_LEVEL_STR)]    = "{lvl-str}",
    [LOG_FMTSYM2IDX(LOG_FMTSYM_MESSAGE_CONTENT)]      = "{msg}",
  };

  assert(sym >= LOG_FMTSYM_OFF
      && sym <  LOG_FMTSYM_END);
  return lookup[LOG_FMTSYM2IDX(sym)];
}

static void
__log_agent_stderr_format_dump(void)
{
  size_t index;

  for (index = 0; index < __log_agent_stderr_format_size(); ++index) {
    int sym = __log_agent_stderr_format_symbol(index);

    if (sym == '\n') {
      printf("\\n");
      continue;
    }

    if (sym >= 0
     && sym <  LOG_FMTSYM_OFF) {
      fputc(sym, stdout);
      continue;
    }

    if (sym >= LOG_FMTSYM_OFF
     && sym <  LOG_FMTSYM_END) {
      fputs(__log_format_dsc_by_sym(sym), stdout);
      continue;
    }
  }
}

#endif // USE_VI_LOG_AGENT_STDERR

void
log_config_dump(void)
{
  printf("Using: "
#if   (USE_VI_LOG_CONFIG_TYPE == 0)
    "default configuration values"
#elif (USE_VI_LOG_CONFIG_TYPE == 1)
    "values from configuration at: \"" VI_LOG_CONFIG_LOCAL "\""
#elif (USE_VI_LOG_CONFIG_TYPE == 2)
    "values from configuration at: \"" VI_LOG_CONFIG_LOCAL_DEFAULT "\""
#endif
  "\n");

  printf("  USE_VI_LOG_LEVEL: %d (%s)\n", USE_VI_LOG_LEVEL, __log_level2s(USE_VI_LOG_LEVEL));
  printf("  USE_VI_LOG_LEVEL_LIMIT: %d (%s)\n", USE_VI_LOG_LEVEL_LIMIT, __log_level2s(USE_VI_LOG_LEVEL_LIMIT));
  printf("  USE_VI_LOG_AGENT_STDERR: %s\n", bool2s(USE_VI_LOG_AGENT_STDERR));
#if USE_VI_LOG_AGENT_STDERR
  printf("    USE_VI_LOG_AGENT_STDERR_FORMAT:\n");
  printf("      \"");
  __log_agent_stderr_format_dump();
  printf("\"\n");
#endif
  printf("  USE_VI_LOG_AGENT_SYSLOG: %s\n", bool2s(USE_VI_LOG_AGENT_SYSLOG));
#if USE_VI_LOG_AGENT_SYSLOG
  printf("    USE_VI_LOG_AGENT_SYSLOG_OPTIONS: 0x%x\n", USE_VI_LOG_AGENT_SYSLOG_OPTIONS);
  printf("    USE_VI_LOG_AGENT_SYSLOG_FACILITY: %d\n", LOG_FAC(USE_VI_LOG_AGENT_SYSLOG_FACILITY));
#endif
  printf("  USE_VI_LOG_AGENTS_COUNT: %d\n", USE_VI_LOG_AGENTS_COUNT);
  printf("  USE_VI_LOG_MUTEX_PTHREAD: %s\n", bool2s(USE_VI_LOG_MUTEX_PTHREAD));
  printf("  USE_VI_LOG_INITFINI_ARRAY: %s\n", bool2s(USE_VI_LOG_INITFINI_ARRAY));
}

#endif // NDEBUG

#endif // defined(VI_LIB_IMPLEMENTATION) || defined(VI_LOG_IMPLEMENTATION)

#endif //<< implementation

#endif // __VI_LOG_H
