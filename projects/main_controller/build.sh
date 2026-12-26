#!/bin/zsh
set -e
ROOT="${0:A:h}"
cd "$ROOT"
export PLATFORMIO_CORE_DIR="$ROOT/.platformio"
"$ROOT/../.pio-venv/bin/pio" run "$@"
