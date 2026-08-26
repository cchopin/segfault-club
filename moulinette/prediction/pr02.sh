#!/usr/bin/env bash
set -euo pipefail
ICI="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
cc -S -O2 -masm=intel "$ICI/fixtures/p02.c" -o "$T/p02.s"
grep -oE 'mov[[:space:]]+eax,[[:space:]]*e[a-z]{2}' "$T/p02.s" | head -1 | grep -oE 'e[a-z]{2}$'
