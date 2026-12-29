# Arcana UCI Engine

A standalone macOS chess engine derived from [Stockfish](https://github.com/official-stockfish/Stockfish). Arcana Chess Studio for Mac communicates with the executable using the Universal Chess Interface (UCI) over standard input and output.

**Engine 1.1 · Studio build 26** · [Version history](CHANGELOG.md) · [Credits and changes](engine/src/ArcanaUCI-NOTICE.txt) · [Source manifest](engine/SHA256SUMS)

## Build and test on macOS

For Studio build 26, check out `v1.1-build.26`. With Xcode and its command line tools selected, run from the repository root.

```sh
bash verify.sh
```

The script verifies all source checksums, builds the universal binary locally, checks debug symbols and tests the UCI handshake. The network is included. No downloads or developer signing identity are needed. See the [original build instructions](engine/README.md) to run individual steps.

The binary is written to `engine/out/ArcanaUCI`. A UCI client can start it directly. The sandbox entitlement file belongs to the helper. The client application, pieces, sounds and game databases are outside this repository.

## Español

Arcana UCI Engine es un motor independiente para macOS basado en Stockfish. Para reproducir la versión 1.1 incluida en la build 26, selecciona la etiqueta `v1.1-build.26` y ejecuta `bash verify.sh` desde la raíz con Xcode instalado. El script comprueba las fuentes, compila para Apple silicon e Intel y verifica que el motor responde por UCI. La red neuronal está incluida. La carpeta `engine` conserva los archivos del ZIP que se puede guardar desde **Acerca de → Licencias de software** en Arcana Chess Studio para Mac.

## Licenses / Licencias

- Engine · [GNU GPLv3](LICENSE). See [AUTHORS](engine/AUTHORS) and the notices in each file. Stockfish developers and Arcana Team. Distributed without warranty to the extent permitted by law.
- NNUE · [CC0 1.0](engine/src/NNUE-CC0.txt), from [Stockfish networks](https://github.com/official-stockfish/networks).
- incbin · Dale Weiler, [UNLICENCE](engine/src/incbin/UNLICENCE).
