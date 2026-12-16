#!/usr/bin/env bash
set -euo pipefail

# Run from repository root, regardless of where script is invoked
cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."

cmake -S . -B build-with-torch \
  --log-level=VERBOSE \
  -DFETCHCONTENT_QUIET=OFF \
  -DCMAKE_BUILD_TYPE=Debug \
  -DBUILD_TESTING=OFF \
  -DVQX_WITH_TORCH=ON \
  -DVQX_DOWNLOAD_TORCH=ON

cmake --build build-with-torch --parallel 2 --verbose
