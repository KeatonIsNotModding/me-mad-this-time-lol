#!/usr/bin/env bash
set -euo pipefail
mkdir -p build
g++ -O3 -fPIC -shared -std=c++17 kms_remover_lib.cpp -o build/libkms_remover.so
echo "Built build/libkms_remover.so"
