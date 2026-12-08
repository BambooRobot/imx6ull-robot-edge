#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TARGET="${1:-host}"   # host | armhf
BUILD_DIR="${ROOT}/build/${TARGET}"
JOBS="${JOBS:-$(nproc)}"

if command -v ninja >/dev/null 2>&1; then
  GENERATOR=( -G Ninja )
else
  GENERATOR=()
fi

mkdir -p "${BUILD_DIR}"

if [[ "${TARGET}" == "host" ]]; then
  cmake -S "${ROOT}" -B "${BUILD_DIR}" "${GENERATOR[@]}" \
    -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    -DROBOT_EDGE_BUILD_TESTS=ON
  cmake --build "${BUILD_DIR}" -j"${JOBS}"
  ctest --test-dir "${BUILD_DIR}" --output-on-failure
elif [[ "${TARGET}" == "armhf" ]]; then
  : "${CROSS_COMPILE:=arm-linux-gnueabihf-}"
  if ! command -v "${CROSS_COMPILE}g++" >/dev/null 2>&1; then
    echo "error: ${CROSS_COMPILE}g++ not found. Install g++-arm-linux-gnueabihf or set CROSS_COMPILE." >&2
    exit 1
  fi
  cmake -S "${ROOT}" -B "${BUILD_DIR}" "${GENERATOR[@]}" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE="${ROOT}/cmake/toolchain-armhf.cmake" \
    -DCROSS_COMPILE="${CROSS_COMPILE}" \
    -DROBOT_EDGE_BUILD_TESTS=OFF
  cmake --build "${BUILD_DIR}" -j"${JOBS}"
else
  echo "usage: $0 [host|armhf]" >&2
  exit 1
fi

echo "OK: built target=${TARGET} in ${BUILD_DIR}"
