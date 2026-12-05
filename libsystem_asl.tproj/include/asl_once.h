/*
 * Copyright (C) 2026 Lubos Dolezel
 *
 * Run-once initialisation for the client library. Without libdispatch and Blocks (the ppc slice, see
 * DARLING_NO_LIBDISPATCH) it is pthread_once; everywhere else dispatch_once.
 */
#ifndef _ASL_ONCE_H_
#define _ASL_ONCE_H_

#ifdef DARLING_NO_LIBDISPATCH
#include <pthread.h>
typedef pthread_once_t asl_once_t;
#define ASL_ONCE_INIT PTHREAD_ONCE_INIT
/* fn is a function taking no arguments */
#define ASL_ONCE(once, fn) pthread_once(&(once), fn)
#else
#include <dispatch/dispatch.h>
typedef dispatch_once_t asl_once_t;
#define ASL_ONCE_INIT 0
#define ASL_ONCE(once, fn) dispatch_once(&(once), ^{ fn(); })
#endif

#endif /* _ASL_ONCE_H_ */
