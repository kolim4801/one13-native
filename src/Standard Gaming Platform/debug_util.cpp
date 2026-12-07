// Modified 2026-10-30 by the JA2 Native Port contributors: portability fixes for GCC/Linux; see git log.
// Copyright (c) 2006-2008 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "debug_util.h"

const void *const *StackTrace::Addresses(size_t* count) {
  *count = trace_.size();
  if (trace_.size())
    return &trace_[0];
  return NULL;
}

void sgp::dumpStackTrace(vfs::String const& msg)
{
	// the first error is the important one anyway
	static bool already_dumping = false;

	if(!already_dumping) // needs a mutes to be sure
	{
		already_dumping = true;
		StackTrace str;
		str.PrintBacktrace(msg.utf8().c_str());
		already_dumping = false;
	}
}

#ifdef __MINGW32__
StackTrace::StackTrace()
{
}

void StackTrace::PrintBacktrace(const char* msg)
{
}

#elif !defined(_WIN32)
// native (glibc): debug_win_util.cpp is the Win32 DbgHelp version
#include <execinfo.h>
#include <cstdio>
StackTrace::StackTrace()
{
  void *buf[64];
  int n = backtrace(buf, 64);
  trace_.assign(buf, buf + (n > 0 ? n : 0));
}

void StackTrace::PrintBacktrace(const char* msg)
{
  fprintf(stderr, "%s\n", msg ? msg : "");
  if (!trace_.empty())
    backtrace_symbols_fd(&trace_[0], (int)trace_.size(), 2);
}
#endif
