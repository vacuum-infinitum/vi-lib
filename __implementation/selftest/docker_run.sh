#!/usr/bin/env bash
set -euo pipefail

_self_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
_repo_dir="$(cd "${_self_dir}/../.." && pwd)"
_dockerfile="${_self_dir}/dockerfile"
_image="vi-lib-selftest:latest"

_rebuild=0
_pass_args=()
for _arg in "$@"; do
  case "${_arg}" in
    --rebuild) _rebuild=1 ;;
    *)         _pass_args+=("${_arg}") ;;
  esac
done

if ! command -v docker >/dev/null 2>&1; then
  echo "error: docker not found in PATH" >&2
  exit 1
fi

if [[ ${_rebuild} -eq 1 ]] || ! docker image inspect "${_image}" >/dev/null 2>&1; then
  echo "=> building ${_image}..."
  docker build \
    ${_rebuild:+--pull --no-cache} \
    -t "${_image}" \
    -f "${_dockerfile}" \
    "${_self_dir}"
fi

exec docker run --rm \
  --cap-add=SYS_PTRACE \
  -v "${_repo_dir}:/src:ro" \
  -w /src \
  "${_image}" \
  ./__implementation/selftest/run.sh "${_pass_args[@]}"
