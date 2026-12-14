#!/usr/bin/env bash
# Cross-compiles tools/cedar-probe for Trimui Smart Pro S (aarch64-linux-gnu).
set -euo pipefail

root="$(cd "$(dirname "$0")/../.." && pwd)"
glibc="${OPENNOW_GLIBC:-2.31}"
out="${OUT:-$root/build-trimui/cedar-probe}"

if ! command -v zig >/dev/null 2>&1; then
    echo "zig is required to cross-compile cedar-probe" >&2
    exit 1
fi

mkdir -p "$(dirname "$out")"
zig cc -target "aarch64-linux-gnu.${glibc}" -O2 -Wall -Wextra \
    -rdynamic \
    "$root/tools/cedar-probe/cedar_probe.c" -ldl -lpthread -o "$out"

echo "Built cedar-probe (aarch64-linux-gnu.${glibc}): $out"
