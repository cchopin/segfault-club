#!/usr/bin/env bash
set -euo pipefail
ICI="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
cc -S -O2 -masm=intel "$ICI/fixtures/p01.c" -o "$T/p01.s"
grep -cE '^[[:space:]]+call' "$T/p01.s" || true
