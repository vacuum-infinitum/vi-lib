// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER_H
#define __VI_COMPILER_H

/* preprocessor, compile-time expressions, diagnostics, attributes & branch hints */
#include "compiler/preprocessor.h"
#include "compiler/expressions.h"
#include "compiler/diagnostics.h"
#include "compiler/attributes.h"
#include "compiler/control_flow.h"

/* core reflection, layout & storage primitives */
#include "compiler/type_of.h"
#include "compiler/size_of.h"
#include "compiler/align_of.h"
#include "compiler/align_as.h"
#include "compiler/thread_local.h"

/* fundamental types & source location */
#include "compiler/types.h"
#include "compiler/source_location.h"

/* assertions & utility statements */
#include "compiler/assert.h"
#include "compiler/discard.h"

/* compound-literal object constructors */
#include "compiler/values.h"

/* compile-time type classification, _Generic groups, traits & limits */
#include "compiler/type_generics.h"
#include "compiler/type_traits_primitives.h"
#include "compiler/type_compatibility.h"
#include "compiler/type_class.h"
#include "compiler/type_traits.h"
#include "compiler/type_limits.h"

/* element/object size, array-count & struct-member introspection */
#include "compiler/element.h"
#include "compiler/object.h"
#include "compiler/count_of.h"
#include "compiler/member_of.h"

/* bit manipulation & alignment helpers & min/max/clamp helpers */
#include "compiler/bit.h"
#include "compiler/align.h"
#include "compiler/minmax.h"

#endif // __VI_COMPILER_H
