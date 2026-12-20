#ifndef __VI_CSTRING_H
#define __VI_CSTRING_H

#define __vi_cstrfy(x) #x
#define vi_cstrfy(x)   __vi_cstrfy(x)

#define vi_cstr_quote(x) "\"" x "\""

#define __vi_cstr_len(x) (sizeof(x) - /* null */ 1)
#define vi_cstr_len(x)   __vi_cstr_len(x)

#define vi_cstrfy_len(x) vi_cstr_len(vi_cstrfy(x))

#define vi_cstrfy_enum_case(x) \
  case (x): return vi_cstrfy(x)

#define vi_cstr_bool(cond) \
  ((cond) ? "true" : "false")


/* TODO: I don't know where to put vi_indent_* yet. */

#define vi_indent_pri      "%*s"
#define vi_indent_arg(len) (int)(len), ""

#endif//__VI_CSTRING_H
