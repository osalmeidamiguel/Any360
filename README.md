# Any360

Any360 is an experimental Xbox 360 executable analysis and recompilation project.

## Current status

The first milestone provides a safe XEX-file parser that validates the header and lists supported image metadata. It does not decrypt games, bypass signatures, or execute Xbox 360 code.

## Build

```bash
cmake -S . -B build
cmake --build build
./build/any360-cli path/to/file.xex
```

On Windows, the executable is typically under `build/Debug/any360-cli.exe`.

## Scope

- Reading and validating XEX containers
- Parsing headers and image sections
- PowerPC instruction analysis
- Intermediate representation generation
- C/C++ source generation
- Incremental host runtime and API support

## Legal and use policy

Only analyze files you own or have permission to analyze. This project is for interoperability and reverse-engineering research and does not include piracy, DRM bypass, or protected-content decryption functionality.

## License

GNU General Public License v3.0. See [LICENSE](LICENSE).
