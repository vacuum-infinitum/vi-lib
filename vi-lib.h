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

/* layer 1: compiler abstractions, types, traits & math primitives */
#include "compiler.h"

/* layer 2: core memory management, views & range algorithms */
#include "memory.h"
#include "algorithms.h"

/* layer 3: sequence & node containers, value wrappers & codecs */
#include "containers.h"
#include "utility.h"

/* layer 4: strings, string views & fluid strings */
#include "string.h"

/* layer 5: timekeeping, formatted stream output & hashing */
#include "time.h"
#include "print.h"
#include "hash.h"

/* embedded section-based unit test runner (always last) */
#include "__implementation/embedded_tests_processor.h"

#endif // __VI_LIB_H
