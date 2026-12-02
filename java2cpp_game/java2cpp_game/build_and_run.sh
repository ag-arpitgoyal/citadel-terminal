#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

c++ -std=c++20 -O2 "$SCRIPT_DIR/engine_cli.cpp" -o "$SCRIPT_DIR/java2cpp_engine_cli"
"$SCRIPT_DIR/java2cpp_engine_cli"
