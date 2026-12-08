#!/usr/bin/env bash
# Lightweight static checks for CI / local use.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "${ROOT}"

fail=0

echo "== source file inventory =="
mapfile -t SOURCES < <(find src include tests -type f \( -name '*.cpp' -o -name '*.hpp' \) | sort)
echo "files=${#SOURCES[@]}"

echo "== clang-format (dry-run) =="
if command -v clang-format >/dev/null 2>&1; then
  if ! clang-format --dry-run --Werror "${SOURCES[@]}"; then
    echo "clang-format check failed" >&2
    fail=1
  else
    echo "clang-format OK"
  fi
else
  echo "clang-format not installed; skip"
fi

echo "== cppcheck =="
if command -v cppcheck >/dev/null 2>&1; then
  if ! cppcheck --quiet --enable=warning,style,performance,portability \
      --error-exitcode=1 \
      --inline-suppr \
      -I include \
      src tests; then
    echo "cppcheck failed" >&2
    fail=1
  else
    echo "cppcheck OK"
  fi
else
  echo "cppcheck not installed; skip"
fi

echo "== basic hygiene =="
if rg -n --glob '!**/build/**' 'TODO\(|FIXME\(|XXX\b' src include tests; then
  echo "warning: found TODO/FIXME markers (non-fatal)"
fi

if [[ "${fail}" -ne 0 ]]; then
  echo "checks FAILED"
  exit 1
fi
echo "checks PASSED"
