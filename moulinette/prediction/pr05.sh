#!/usr/bin/env bash
set -euo pipefail
ICI="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
cc -S -O2 -masm=intel "$ICI/fixtures/p05.c" -o "$T/p05.s"
n=$(grep -cE '^[[:space:]]+j' "$T/p05.s" || true)
if [ "$n" -eq 0 ]; then echo non; else echo oui; fi
