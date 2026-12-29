#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-only
set -euo pipefail
cd "$(dirname "$0")/engine"
shasum -a 256 -c SHA256SUMS
bash src/build_mac_uci.sh "$PWD/out"
bash src/verify_mac_symbols.sh "$PWD/out/ArcanaUCI" "$PWD/out/ArcanaUCI.dSYM"
reply=$(printf 'uci\nisready\nquit\n' | out/ArcanaUCI)
for expected in 'id name Arcana 1.1' uciok readyok; do
    grep -Fx "$expected" <<< "$reply"
done
