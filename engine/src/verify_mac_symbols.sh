#!/bin/bash
set -euo pipefail
lib=$1
symbols=$2
unit=arcana_bridge.cpp
if [[ "$lib" == */ArcanaUCI ]]; then unit=uci.cpp; fi
for arch in arm64 x86_64; do
    uuid() { dwarfdump --uuid "$1" | awk -v a="($arch)" '$3==a {print $2}'; }
    expected=$(uuid "$lib")
    if [[ -z "$expected" || "$expected" != "$(uuid "$symbols")" ]]; then
        echo "error: $lib $arch dSYM mismatch. Run bash src/build_mac_engine.sh" >&2
        exit 1
    fi
    dwarfdump --arch="$arch" --debug-info "$symbols" | grep -F "$unit" >/dev/null
    echo "$arch $expected OK"
done
