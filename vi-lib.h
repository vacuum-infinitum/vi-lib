// ----------------------------------------------------------------------------
// vi-lib.h - v1.0.0 - https://gitlab.com/vacuum-infinitum/vi-lib
//
// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Header-only utility library for C17/C23 projects.
// ----------------------------------------------------------------------------


#ifndef __VI_LIB_H
#define __VI_LIB_H

/* build & implementation configuration (always first) */
#include "__implementation/config.h"

/* compiler abstractions, types, traits & math primitives */
#include "compiler.h"

/* core memory & range algorithms */
#include "memory.h"
#include "algorithms.h"

/* string & container types */
#include "string.h"
#include "containers.h"

/* higher-level utilities, hashing, time & formatted output */
#include "utility.h"
#include "hash.h"
#include "time.h"
#include "print.h"

/* embedded section-based unit test runner (always last) */
#include "__implementation/embedded_tests_processor.h"

#endif // __VI_LIB_H
