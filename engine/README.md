# ArcanaUCI for macOS — build 25

Standalone Stockfish derivative, GPLv3. See Copying.txt, AUTHORS and
src/ArcanaUCI-NOTICE.txt for modifications, network provenance and credits.
The embedded NNUE file is included under CC0. incbin terms are in src/incbin/UNLICENCE.

On macOS with Xcode and its command line tools selected, from this folder:

    shasum -a 256 -c SHA256SUMS
    bash src/build_mac_uci.sh "$PWD/out"
    bash src/verify_mac_symbols.sh "$PWD/out/ArcanaUCI" "$PWD/out/ArcanaUCI.dSYM"
    printf 'uci\nisready\nquit\n' | out/ArcanaUCI

Expect uciok and readyok. This offline build targets Apple silicon and Intel
(macOS 13+). The build script selects UCI_ONLY=yes. Other Makefile modes
are unrelated and unsupported here. No developer identity is required.
Use standard UCI via stdin/stdout from any compatible client.
src/embed_mac_uci.sh and the sandbox inheritance entitlements in ArcanaStudio
are provided for reference for embedding/signing in Xcode. Neither is
required to run the engine on its own. The client application is separate.
