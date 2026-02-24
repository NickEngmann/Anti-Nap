#!/bin/bash
set -e

# Install dependencies
apt-get update
apt-get install -y gcc git curl python3 python3-pip python3-venv cmake
pip install --no-cache-dir --break-system-packages pytest 2>&1 | tail -3

# Compile the test
gcc -o test_worker test_worker.c -I./worker_src/c -DPEBBLE_SIMULATOR

# Run the test
./test_worker
