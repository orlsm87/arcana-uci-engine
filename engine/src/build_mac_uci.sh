#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
out=${1:?absolute output directory required}
mkdir -p "$out"
work=$(mktemp -d /tmp/arcana-uci.XXXXXXXX)
trap 'rm -rf "$work"' EXIT
export LC_ALL=C
# Keep builds independent of an enclosing clone, private source paths and stale objects.
unset GIT_DIR GIT_WORK_TREE GIT_INDEX_FILE
export GIT_CEILING_DIRECTORIES=/tmp:/private/tmp
echo "134a887f4c8ff7bf7284177a3b3fc6ff9cef95ba89eb8db3079a8e507f7126af  nn-134a887f4c8f.nnue" | shasum -a 256 -c -
for arch in apple-silicon x86-64; do
    dir="$work/$arch"
    mkdir "$dir"
    cp Makefile *.cpp *.h "$dir/"
    rm -f "$dir"/arcana_{bridge.cpp,bridge.h,mate_graph.h,pawn_graph.h}
    for part in incbin nnue syzygy universal; do
        rsync -a --include='*/' --include='*.cpp' --include='*.h' --exclude='*' "$part/" "$dir/$part/"
    done
    cp nn-134a887f4c8f.nnue "$dir/"
    MACOSX_DEPLOYMENT_TARGET=13.0 make -C "$dir" -j"${JOBS:-5}" arcana UCI_ONLY=yes ARCH="$arch" COMP=clang \
        EXTRACXXFLAGS="-g -fdebug-compilation-dir=/ArcanaUCI -ffile-prefix-map=$dir=/ArcanaUCI -ffile-prefix-map=/private$dir=/ArcanaUCI" EXTRALDFLAGS="-Wl,-object_path_lto,$dir/lto.o"
done
lipo -create "$work"/{apple-silicon,x86-64}/arcana -output "$work/ArcanaUCI"
dsymutil "$work/ArcanaUCI" -o "$work/ArcanaUCI.dSYM"
ditto "$work/ArcanaUCI.dSYM" "$out/ArcanaUCI.dSYM"
mv -f "$work/ArcanaUCI" "$out/ArcanaUCI"
