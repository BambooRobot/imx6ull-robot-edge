#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
exec "${ROOT}/bin/robot_edge_agent" --config "${ROOT}/configs/agent.yaml"
