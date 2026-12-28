#!/bin/sh
# 수식 엔진을 다시 짓는다. 준비: pip install ziglang
cd "$(dirname "$0")"
python3 -m ziglang cc -target wasm32-freestanding -O2 -w -nostdlib -fno-sanitize=all -Wl,--no-entry -Wl,-z,stack-size=1048576 엔진.c -o ../src/hwpeq.wasm
