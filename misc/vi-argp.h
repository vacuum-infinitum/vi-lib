#ifndef __VI_ARGP_H
#define __VI_ARGP_H

#include <argp.h>

#define argp_options_group(doc, group) \
  { NULL, 0, NULL, 0, doc, group }

#define argp_option_sentinel() \
  { NULL, 0, NULL, 0, NULL, 0 }

#define argp_child_sentinel() \
  { NULL, 0, NULL, 0 }

#endif//__VI_ARGP_H
