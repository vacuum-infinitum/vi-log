// ----------------------------------------------------------------------------
// vi-log.h - v1.0.0 - https://gitlab.com/vacuum-infinitum/vi-log
//
// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Part of a header-only library for logging.
//
// This part contains common definitions that are used by vi-log.h
// and can be used by custom configuration header.
//
// For more details look inside main header: vi-log.h
// ----------------------------------------------------------------------------

#ifndef __VI_LOG_COMMON_H
#define __VI_LOG_COMMON_H

// ----------------------------------------------------------------------------
// `LOG_LEVEL_*` macros define logging levels that are used to set current
// and maximal logging levels for messages, and by `log_vexec()`, `log_exec()`
// functions for logging calls.
// ----------------------------------------------------------------------------

#define LOG_LEVEL_OFF 0
#define LOG_LEVEL_ERR 1
#define LOG_LEVEL_WRN 2
#define LOG_LEVEL_INF 3
#define LOG_LEVEL_DBG 4
#define LOG_LEVEL_TRC 5

// ----------------------------------------------------------------------------
// `LOG_FMT*` marcos are used to define output format for messages.
//
// To define an output format use `LOG_FMTARR*()` macro passing as arguments
// either ASCII symbols in range [0..255] or `LOG_FMTSYM_*` macros
// in range [LOG_FMTSYM_OFF, LOG_FMTSYM_END].
//
// EXAMPLE:
//  #define VI_LOG_CFG_AGENT_STDERR
//  #define VI_LOG_CFG_AGENT_STDERR_FORMAT
//    LOG_FMTARR(
//      '[',
//      LOG_FMTSYM_MESSAGE_LEVEL_STR,
//      ']',
//      ' ',
//      LOG_FMTSYM_MESSAGE_CONTENT,
//      '\n'
//    )
//
//  When a message is processed by the logger, for example:
//    LogI("some info message %d", 42);
//  stderr-agent, enabled by the first macro, will compose an output message
//  according to format, defined by the second macro, resulting in this output:
//    [inf] some info message 42
//
// NOTE_1: there is a default format for stderr-agent,
//         so it's not required to define one yourself
//
// NOTE_2: in the current implementation any unrecognized characters
//         or values out of range [0, LOG_FMTSYM_END] are ignored
//
// NOTE_3: For now this format is used only by stderr-agent.
// ----------------------------------------------------------------------------

#define LOG_FMTSYM_OFF                  256
#define LOG_FMTIDX2SYM(x)               ((x) + LOG_FMTSYM_OFF)
#define LOG_FMTSYM2IDX(x)               ((x) - LOG_FMTSYM_OFF)

#define LOG_FMTSYM_PROCESS_ID           LOG_FMTIDX2SYM(0)
#define LOG_FMTSYM_PROCESS_NAME         LOG_FMTIDX2SYM(1)
#define LOG_FMTSYM_SOURCE_FILE_NAME     LOG_FMTIDX2SYM(2)
#define LOG_FMTSYM_SOURCE_FILE_LINE     LOG_FMTIDX2SYM(3)
#define LOG_FMTSYM_SOURCE_FUNCTION_NAME LOG_FMTIDX2SYM(4)
#define LOG_FMTSYM_MESSAGE_TIME         LOG_FMTIDX2SYM(5)
#define LOG_FMTSYM_MESSAGE_LEVEL_NUM    LOG_FMTIDX2SYM(6)
#define LOG_FMTSYM_MESSAGE_LEVEL_STR    LOG_FMTIDX2SYM(7)
#define LOG_FMTSYM_MESSAGE_CONTENT      LOG_FMTIDX2SYM(8)
#define LOG_FMTSYM_END                  LOG_FMTIDX2SYM(9)

#define LOG_FMTARR(...)                 { __VA_ARGS__ }
#define LOG_FMTARR_LINE(...)            LOG_FMTARR(__VA_ARGS__, '\n')

#endif // __VI_LOG_COMMON_H
