#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

docker run --rm --platform linux/amd64 \
  -v "$SCRIPT_DIR:/work" \
  -w /work \
  ubuntu:22.04 \
  bash -lc 'apt-get update && apt-get install -y g++ && g++ -std=c++20 -O2 engine_cli.cpp -o java2cpp_engine_cli_linux_amd64'
