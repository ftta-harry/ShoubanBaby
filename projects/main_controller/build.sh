#!/bin/zsh
set -e
ROOT="${0:A:h}"
cd "$ROOT"
PIO="${PIO:-pio}"
"$PIO" run "$@"
