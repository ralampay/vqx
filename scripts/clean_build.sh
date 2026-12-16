#!/usr/bin/env bash
set -euo pipefail

# Run from repository root, regardless of where script is invoked
cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."

rm -rf -- build build-local build-torch-check build-with-torch
