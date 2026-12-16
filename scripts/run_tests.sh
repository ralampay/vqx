#!/usr/bin/env bash
set -euo pipefail

# Run from repository root, regardless of where script is invoked
cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."

echo "Building with BUILD_TESTING=ON"
cmake -S . -B build-local -DBUILD_TESTING=ON

echo "Building artifacts..."
cmake --build build-local --parallel 2

echo "Running tests..."
ctest --test-dir build-local --output-on-failure
