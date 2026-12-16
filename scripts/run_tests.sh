#!/usr/bin/env bash
set -euo pipefail

# Run from repository root, regardless of where script is invoked
cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."

BUILD_DIR="build-local"

cleanup() {
  echo "Cleaning up test artifacts..."
  rm -rf -- "$BUILD_DIR"
}

trap cleanup EXIT

echo "Configuring tests..."
cmake -S . -B "$BUILD_DIR" -DBUILD_TESTING=ON

echo "Building artifacts..."
cmake --build "$BUILD_DIR" --parallel 2

echo "Running tests..."
ctest --test-dir "$BUILD_DIR" \
  --output-on-failure \
  --no-tests=error \
  "$@"
