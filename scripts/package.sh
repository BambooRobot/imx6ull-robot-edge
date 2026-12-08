#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TARGET="${1:-armhf}"
BUILD_DIR="${ROOT}/build/${TARGET}"
VERSION="$(grep -E 'project\(robot_edge_agent VERSION' "${ROOT}/CMakeLists.txt" | sed -E 's/.*VERSION ([0-9.]+).*/\1/')"
OUT_DIR="${ROOT}/dist"
STAGE="${OUT_DIR}/stage-${TARGET}"
NAME="robot_edge_agent-${VERSION}-${TARGET}"
TARBALL="${OUT_DIR}/${NAME}.tar.gz"

if [[ ! -x "${BUILD_DIR}/robot_edge_agent" ]]; then
  echo "error: missing binary ${BUILD_DIR}/robot_edge_agent (run scripts/build.sh ${TARGET} first)" >&2
  exit 1
fi

rm -rf "${STAGE}"
mkdir -p "${STAGE}/bin" "${STAGE}/configs" "${STAGE}/share"
cp "${BUILD_DIR}/robot_edge_agent" "${STAGE}/bin/"
cp "${ROOT}/configs/agent.yaml" "${STAGE}/configs/"
cp "${ROOT}/packaging/run.sh" "${ROOT}/packaging/stop.sh" "${STAGE}/bin/"
chmod +x "${STAGE}/bin/"*

# Record build identity for board-side checks.
{
  echo "name=robot_edge_agent"
  echo "version=${VERSION}"
  echo "target=${TARGET}"
  echo "built_at=$(date -u +%Y-%m-%dT%H:%M:%SZ)"
  if command -v "${CROSS_COMPILE:-arm-linux-gnueabihf-}readelf" >/dev/null 2>&1; then
    echo -n "elf="
    "${CROSS_COMPILE:-arm-linux-gnueabihf-}readelf" -h "${STAGE}/bin/robot_edge_agent" | awk '/Machine:/{print $2" "$3}' | head -1
  elif command -v file >/dev/null 2>&1; then
    echo -n "file="
    file "${STAGE}/bin/robot_edge_agent"
  fi
} > "${STAGE}/share/BUILD_INFO"

mkdir -p "${OUT_DIR}"
tar -C "${STAGE}" -czf "${TARBALL}" .
echo "OK: ${TARBALL}"
ls -lh "${TARBALL}"
