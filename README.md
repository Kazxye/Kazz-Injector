# Kazz Injector

A modern DLL injection utility built with C++20 and ImGui, designed for educational purposes and legitimate software development workflows.

![C++](https://img.shields.io/badge/C%2B%2B-20-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)

## Overview

Kazz Injector demonstrates Windows internals concepts including process manipulation, memory management, and dynamic library loading. The project serves as a practical reference for understanding how debuggers, profilers, and modding tools interact with running processes.

## Features

- **Process Management** — Real-time enumeration with search filtering
- **Multiple Injection Methods** — LoadLibrary and Manual Mapping techniques
- **Modern Interface** — Hardware-accelerated GUI using DirectX 11 and ImGui
- **Drag & Drop** — Direct DLL file dropping onto the interface
- **Injection History** — Track previous injections with timestamps
- **Detailed Logging** — Comprehensive operation logging for debugging

## Building

### Requirements

- Windows 10/11
- CMake 3.20+
- MSVC 2022 or MinGW-w64 (GCC 12+)
- DirectX 11 SDK (included in Windows SDK)

### CLion Setup

1. Open the project folder in CLion
2. CLion will automatically detect CMakeLists.txt
3. Select your toolchain (Visual Studio or MinGW)
4. Build → Build Project (Ctrl+F9)

### Command Line

```bash
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

The executable will be located in `build/bin/`.

## Usage

1. Launch KazzInjector.exe (Run as Administrator for system processes)
2. Select a target process from the list or use the search filter
3. Load a DLL using the file browser or drag & drop
4. Click "Inject" and monitor the status in the log panel

## Project Structure

```
KazzInjector/
├── src/
│   ├── main.cpp              # Application entry point
│   ├── core/
│   │   ├── injector.*        # Injection engine
│   │   └── process.*         # Process enumeration
│   ├── gui/
│   │   ├── application.*     # ImGui application wrapper
│   │   └── theme.hpp         # Visual styling
│   └── utils/
│       └── logger.*          # Logging system
├── assets/
│   └── icon.ico              # Application icon
└── docs/
    └── ETHICS.md             # Ethical usage guidelines
```

## Technical Details

### Injection Methods

**LoadLibrary Remote Thread**
Creates a remote thread in the target process that calls LoadLibraryA with the DLL path. This is the standard method used by debuggers and profilers.

**Manual Mapping** *(Advanced)*
Manually maps the DLL into target memory, resolving imports and relocations. Bypasses some detection mechanisms but requires deeper PE knowledge.

### Security Considerations

The application requires appropriate privileges to interact with processes. Injecting into protected processes (anti-cheat, system services) may trigger security software or cause instability.

## Legal Notice

This tool is provided for educational and legitimate development purposes only. Users are responsible for ensuring compliance with applicable laws and software terms of service. See [ETHICS.md](docs/ETHICS.md) for detailed guidelines.

## License

MIT License — See [LICENSE](LICENSE) for details.

## Author

**Kazys** — [github.com/Kazxye](https://github.com/Kazxye)

## Acknowledgments

- [Dear ImGui](https://github.com/ocornut/imgui) — Immediate mode GUI library
- [Microsoft Docs](https://docs.microsoft.com/) — Windows API documentation
