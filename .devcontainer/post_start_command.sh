#!/bin/bash
set -euo pipefail 

run_gemini_ownership() {
    if [ "$(stat -c '%U' /workspace/.gemini)" != "devuser" ]; then
        sudo chown -R devuser:devuser /workspace/.gemini
    fi
}

run_clang_preset() {
    cmake --preset clang-debug
}

run() {
    run_gemini_ownership
    run_clang_preset
}

run