#!/usr/bin/env bash
set -euo pipefail

_usage() {
  cat << EOF
usage: $(basename "$0") [options]

options:
  -c, --compiler <gcc|clang>      compiler to use; repeatable (default: all installed)
  -s, --std      <gnu17|gnu23>    C standard to test; repeatable (default: gnu17, gnu23)
  -m, --mode     <debug|release>  build mode to test; repeatable (default: debug, release)
  -h, --help                      show this help message
EOF
}

_parse_opt_arg() {
  local    opt="$1"
  local    argc="$2"
  local    val="${3:-}"
  local    allowed="$4"
  local -n result="$5"

  if [[ ${argc} -lt 2 ]]; then
    echo "error: ${opt} requires an argument" >&2
    exit 1
  fi

  if [[ " ${allowed} " != *" ${val} "* ]]; then
    echo "error: unsupported ${opt} value '${val}' (expected: ${allowed// /, })" >&2
    exit 1
  fi

  result+=("${val}")
}

_resolve_std_flag() {
  local cc="$1"
  local std="$2"

  if [[ "${std}" == "gnu23" ]]; then
    if "${cc}" -std=gnu23 -x c /dev/null -fsyntax-only >/dev/null 2>&1; then
      printf '%s\n' "-std=gnu23"
    else
      printf '%s\n' "-std=gnu2x"
    fi
  else
    printf '%s\n' "-std=${std}"
  fi
}

_self_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
_harness_src="${_self_dir}/harness.c"

_compilers=()
_standards=()
_modes=()
while [[ $# -gt 0 ]]; do
  case "$1" in
    -c|--compiler) _parse_opt_arg "$1" $# "${2:-}" "gcc clang"     _compilers; shift 2 ;;
    -s|--std)      _parse_opt_arg "$1" $# "${2:-}" "gnu17 gnu23"   _standards; shift 2 ;;
    -m|--mode)     _parse_opt_arg "$1" $# "${2:-}" "debug release" _modes;     shift 2 ;;
    -h|--help)     _usage; exit 0 ;;
    *)
      echo "error: unknown option '$1'" >&2
      _usage >&2
      exit 1
      ;;
  esac
done

_explicit_cc=1
if [[ ${#_compilers[@]} -eq 0 ]]; then
  _explicit_cc=0
  _compilers=(gcc clang)
fi
if [[ ${#_standards[@]} -eq 0 ]]; then
  _standards=(gnu17 gnu23)
fi
if [[ ${#_modes[@]}     -eq 0 ]]; then
  _modes=(debug release)
fi

_warn_flags=(
  # base warning sets & promotion
  -Wall
  -Wextra
  -Werror

  # shadowing & implicit conversions
  -Wshadow
  -Wconversion

  # pointer & prototype strictness
  -Wpointer-arith
  -Wstrict-prototypes
  -Wold-style-definition
  -Wmissing-prototypes

  # preprocessor & string literals
  -Wundef
  -Wwrite-strings
)

_tmp_dir="$(mktemp -d)"
trap 'rm -rf "${_tmp_dir}"' EXIT

_rows=()
_ran_cnt=0
_fail_cnt=0

for _cc in "${_compilers[@]}"; do
  if ! command -v "${_cc}" >/dev/null 2>&1; then
    if [[ ${_explicit_cc} -eq 1 ]]; then
      echo "error: requested compiler '${_cc}' not found in PATH" >&2
      exit 1
    fi
    _rows+=("SKIP:${_cc}")
    continue
  fi

  for _std in "${_standards[@]}"; do
    _std_flag="$(_resolve_std_flag "${_cc}" "${_std}")"
    _std_disp="${_std_flag#-std=}"

    for _mode in "${_modes[@]}"; do
      case "${_mode}" in
        debug)   _mode_flags=(-O0 -ggdb)    ;;
        release) _mode_flags=(-O3 -DNDEBUG) ;;
      esac

      printf -v _label "%-5s | %-5s | %s" "${_cc}" "${_std_disp}" "${_mode}"
      _bin="${_tmp_dir}/vi_lib_selftest_${_cc}_${_std_disp}_${_mode}"

      echo "=> testing ${_label} (${_mode_flags[*]})..."
      if "${_cc}" "${_harness_src}" \
          "${_std_flag}" \
          "${_mode_flags[@]}" \
          "${_warn_flags[@]}" \
          -o "${_bin}" \
        && "${_bin}"
      then
        _rows+=("PASS:${_label}")
      else
        _rows+=("FAIL:${_label}")
        _fail_cnt=$((_fail_cnt + 1))
      fi
      echo ""
      _ran_cnt=$((_ran_cnt + 1))
    done
  done

done

if [[ ${_ran_cnt} -eq 0 ]]; then
  echo "error: neither gcc nor clang found in PATH" >&2
  exit 1
fi

if [[ -t 1 ]]; then
  _cr=$'\e[31m'
  _cg=$'\e[32m'
  _cy=$'\e[33m'
  _c0=$'\e[0m'
else
  _cr=""
  _cg=""
  _cy=""
  _c0=""
fi

printf "=> summary\n"
printf "=> %-4s : %-5s | %-5s | %s\n" "STAT" "CC" "STD" "MODE"
printf "=> %s\n" "-----------------------------"
for _row in "${_rows[@]}"; do
  _stat="${_row%%:*}"
  _label="${_row#*:}"
  case "${_stat}" in
    PASS) printf "=> %s%-4s%s : %s\n" "${_cg}" "${_stat}" "${_c0}" "${_label}" ;;
    SKIP) printf "=> %s%-4s%s : %s\n" "${_cy}" "${_stat}" "${_c0}" "${_label}" ;;
    FAIL) printf "=> %s%-4s%s : %s\n" "${_cr}" "${_stat}" "${_c0}" "${_label}" >&2 ;;
  esac
done

[[ ${_fail_cnt} -eq 0 ]]
