#!/usr/bin/env bash
set -euo pipefail

_supported_compilers=(gcc clang)
_supported_standards=(gnu17 gnu23)
_supported_modes=(debug sanitize release lto)

_default_jobs() {
  if command -v nproc >/dev/null 2>&1; then
    nproc
  else
    getconf _NPROCESSORS_ONLN 2>/dev/null || printf '4\n'
  fi
}

_join_by() {
  local sep="$1"
  shift
  local first="$1"
  shift
  printf '%s' "${first}" "${@/#/${sep}}"
}

_usage() {
  cat << EOF
usage: $(basename "$0") [options]

options:
  -c, --compiler <$(_join_by '|' "${_supported_compilers[@]}")>
    Compiler to use. Repeatable (default: all installed)

  -s, --std <$(_join_by '|' "${_supported_standards[@]}")>
    C standard to test. Repeatable (default: $(_join_by ', ' "${_supported_standards[@]}"))

  -m, --mode <$(_join_by '|' "${_supported_modes[@]}")>
    Build mode to test. Repeatable (default: $(_join_by ', ' "${_supported_modes[@]}"))

  -j, --jobs <N>
    Max concurrent jobs; 0 for unlimited (default: $(_default_jobs))

  -v, --verbose
    Print job logs even on PASS

  -h, --help
    Show this help message
EOF
}

_parse_opt_arg() {
  local    opt="$1"
  local    argc="$2"
  local    val="${3:-}"
  local -n allowed_ref="$4"
  local -n result_ref="$5"

  if [[ ${argc} -lt 2 ]]; then
    echo "error: ${opt} requires an argument" >&2
    exit 1
  fi

  local item
  for item in "${allowed_ref[@]}"; do
    if [[ "${item}" == "${val}" ]]; then
      result_ref+=("${val}")
      return 0
    fi
  done

  echo "error: unsupported ${opt} value '${val}' (expected: $(_join_by ', ' "${allowed_ref[@]}"))" >&2
  exit 1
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
_jobs="$(_default_jobs)"
_verbose=0

while [[ $# -gt 0 ]]; do
  case "$1" in
    -c|--compiler) _parse_opt_arg "$1" $# "${2:-}" _supported_compilers _compilers; shift 2 ;;
    -s|--std)      _parse_opt_arg "$1" $# "${2:-}" _supported_standards _standards; shift 2 ;;
    -m|--mode)     _parse_opt_arg "$1" $# "${2:-}" _supported_modes     _modes;     shift 2 ;;
    -j|--jobs)
      if [[ $# -lt 2 || ! "${2:-}" =~ ^[0-9]+$ ]]; then
        echo "error: $1 requires a non-negative integer (0 = unlimited)" >&2
        exit 1
      fi
      _jobs="$2"
      shift 2
      ;;
    -v|--verbose)  _verbose=1; shift ;;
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
  _compilers=("${_supported_compilers[@]}")
fi
if [[ ${#_standards[@]} -eq 0 ]]; then
  _standards=("${_supported_standards[@]}")
fi
if [[ ${#_modes[@]}     -eq 0 ]]; then
  _modes=("${_supported_modes[@]}")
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

_run_one() {
  local cc="$1"
  local std_flag="$2"
  local bin="$3"
  shift 3
  local mode_flags=("$@")

  "${cc}" "${_harness_src}" \
    "${std_flag}" \
    "${mode_flags[@]}" \
    "${_warn_flags[@]}" \
    -o "${bin}" \
  && UBSAN_OPTIONS=abort_on_error=1:print_stacktrace=1 \
     ASAN_OPTIONS=abort_on_error=1:detect_leaks=1 \
     "${bin}"
}

_tmp_dir="$(mktemp -d)"
trap 'rm -rf "${_tmp_dir}"' EXIT

_rows=()
_pids=()
_job_labels=()
_job_logs=()
_fail_cnt=0
_active_jobs=0

if [[ ${_jobs} -eq 0 ]]; then
  printf "==> queuing targets (parallel: unlimited)\n"
else
  printf "==> queuing targets (max parallel: %d)\n" "${_jobs}"
fi

for _cc in "${_compilers[@]}"; do
  if ! command -v "${_cc}" >/dev/null 2>&1; then
    if [[ ${_explicit_cc} -eq 1 ]]; then
      echo "error: requested compiler '${_cc}' not found in PATH" >&2
      exit 1
    fi
    _rows+=("SKIP:${_cc}")
    _job_logs+=("")
    continue
  else
    printf "==> ==> ${_cc} %s\n" $("${_cc}" -dumpfullversion 2>/dev/null || "${_cc}" -dumpversion)
  fi

  for _std in "${_standards[@]}"; do
    _std_flag="$(_resolve_std_flag "${_cc}" "${_std}")"
    _std_disp="${_std_flag#-std=}"

    for _mode in "${_modes[@]}"; do
      case "${_mode}" in
        debug)    _mode_flags=(-O0 -ggdb) ;;
        sanitize) _mode_flags=(-O1 -ggdb -fsanitize=address,undefined -fno-omit-frame-pointer) ;;
        release)  _mode_flags=(-O3 -DNDEBUG) ;;
        lto)      _mode_flags=(-O3 -DNDEBUG -flto -fdata-sections -Wl,--gc-sections) ;;
      esac

      printf -v _label "%-5s | %-5s | %s" "${_cc}" "${_std_disp}" "${_mode}"
      _bin="${_tmp_dir}/vi_lib_selftest_${_cc}_${_std_disp}_${_mode}"
      _log="${_tmp_dir}/vi_lib_selftest_${_cc}_${_std_disp}_${_mode}.log"

      while [[ ${_jobs} -gt 0 && ${_active_jobs} -ge ${_jobs} ]]; do
        wait -n || true
        _active_jobs=$((_active_jobs - 1))
      done

      _run_one "${_cc}" "${_std_flag}" "${_bin}" "${_mode_flags[@]}" >"${_log}" 2>&1 &
      _pid="$!"
      _pids+=("${_pid}")
      _job_labels+=("${_label}")
      _job_logs+=("${_log}")
      _active_jobs=$((_active_jobs + 1))
      printf "    [pid %4d] %s\n" "${_pid}" "${_label}"
    done
  done
done

if [[ ${#_pids[@]} -eq 0 ]]; then
  echo "error: neither gcc nor clang found in PATH" >&2
  exit 1
fi

if [[ ${_jobs} -ne 1 ]]; then
  printf "\n==> waiting for remaining targets to finish...\n"
fi

_job_idx=0
for _i in "${!_pids[@]}"; do
  while [[ "${_rows[_job_idx]:-}" == SKIP:* ]]; do
    _job_idx=$((_job_idx + 1))
  done

  if wait "${_pids[_i]}"; then
    _rows[_job_idx]="PASS:${_job_labels[_i]}"
  else
    _rows[_job_idx]="FAIL:${_job_labels[_i]}"
    _fail_cnt=$((_fail_cnt + 1))
  fi
  _job_idx=$((_job_idx + 1))
done

for _i in "${!_rows[@]}"; do
  _row="${_rows[_i]}"
  if [[ "${_row}" == FAIL:* ]]; then
    printf "\n==> failure log: %s\n" "${_row#FAIL:}" >&2
    cat "${_job_logs[_i]}" >&2
  elif [[ ${_verbose} -eq 1 && "${_row}" == PASS:* ]]; then
    printf "\n==> log: %s\n" "${_row#PASS:}"
    cat "${_job_logs[_i]}"
  fi
done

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

printf "\n"
printf "==> run summary\n"
printf "    %-4s | %-5s | %-5s | %s\n" "STAT" "CC" "STD" "MODE"
for _row in "${_rows[@]}"; do
  _stat="${_row%%:*}"
  _label="${_row#*:}"
  case "${_stat}" in
    PASS) printf "    %s%-4s%s | %s\n" "${_cg}" "${_stat}" "${_c0}" "${_label}"     ;;
    SKIP) printf "    %s%-4s%s | %s\n" "${_cy}" "${_stat}" "${_c0}" "${_label}"     ;;
    FAIL) printf "    %s%-4s%s | %s\n" "${_cr}" "${_stat}" "${_c0}" "${_label}" >&2 ;;
  esac
done

[[ ${_fail_cnt} -eq 0 ]]
