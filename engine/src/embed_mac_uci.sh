#!/bin/bash
set -euo pipefail
cd "$PROJECT_DIR/../src"
cache="$PROJECT_TEMP_DIR/ArcanaUCI-build"
# Never use a stale executable after a source, network or toolchain change.
key=$( { xcrun clang --version; find . -type f \( -name '*.cpp' -o -name '*.h' -o -name '*.nnue' -o -name 'Makefile' -o -name 'build_mac_uci.sh' \) -print | LC_ALL=C sort | while read -r file; do shasum -a 256 "$file"; done; } | shasum -a 256)
if [[ ! -x "$cache/ArcanaUCI" || ! -d "$cache/ArcanaUCI.dSYM" || "$key" != "$(cat "$cache/key" 2>/dev/null || true)" ]]; then
  bash build_mac_uci.sh "$cache"
  echo "$key" > "$cache/key"
fi
dest="$TARGET_BUILD_DIR/$CONTENTS_FOLDER_PATH/Helpers"
mkdir -p "$dest"
install -m 755 "$cache/ArcanaUCI" "$dest/ArcanaUCI"
if [[ "${CODE_SIGNING_ALLOWED:-YES}" == YES ]]; then
  codesign --force --options runtime --sign "${EXPANDED_CODE_SIGN_IDENTITY:--}" --entitlements "$PROJECT_DIR/Resources/ArcanaUCI.entitlements" "$dest/ArcanaUCI"
fi
if [[ "$CONFIGURATION" == Release ]]; then
  ditto "$cache/ArcanaUCI.dSYM" "$DWARF_DSYM_FOLDER_PATH/ArcanaUCI.dSYM"
  bash verify_mac_symbols.sh "$dest/ArcanaUCI" "$DWARF_DSYM_FOLDER_PATH/ArcanaUCI.dSYM"
fi
legal="$TARGET_BUILD_DIR/$CONTENTS_FOLDER_PATH/Resources/ArcanaUCI-Licenses"
mkdir -p "$legal"
install -m 644 ../AUTHORS ../Copying.txt NNUE-CC0.txt ArcanaUCI-NOTICE.txt "$legal/"
install -m 644 incbin/UNLICENCE "$legal/incbin-UNLICENCE"
# install can propagate quarantine from downloaded license texts (ITMS-91109).
for notice in "$legal"/{AUTHORS,Copying.txt,NNUE-CC0.txt,ArcanaUCI-NOTICE.txt,incbin-UNLICENCE}; do
  if /usr/bin/xattr -p com.apple.quarantine "$notice" >/dev/null 2>&1; then
    /usr/bin/xattr -d com.apple.quarantine "$notice"
  fi
done
