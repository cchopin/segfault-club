#!/usr/bin/env bash
set -euo pipefail
ICI="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
cc -O2 "$ICI/fixtures/p00.c" -o "$T/p00"
"$T/p00"
