// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_ARGP_H
#define __VI_ARGP_H

#include <argp.h>

#define argp_options_group(doc, group) \
  { nullptr, 0, nullptr, 0, doc, group }

#define argp_option_sentinel() \
  { nullptr, 0, nullptr, 0, nullptr, 0 }

#define argp_child_sentinel() \
  { nullptr, 0, nullptr, 0 }

#endif//__VI_ARGP_H
