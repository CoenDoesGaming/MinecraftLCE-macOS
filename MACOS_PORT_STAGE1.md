# Minecraft LCE macOS ARM64 port — Stage 1

## Scope

This overlay adds a macOS-only CMake entry point, packages the already-tested SDL3/Metal prototype within the repository, and provides a read-only dependency audit. It does not alter the existing Visual Studio project files or shared engine code.

## Apply

Copy the contents of this overlay into the root of your local `MinecraftLCE-7thGen` checkout. The only new root file is `CMakeLists.txt`; the inspected repository root did not contain one. If your local checkout has since gained a `CMakeLists.txt`, stop and compare it before overwriting. Copy the overlay contents into the repository root, preserving the directory structure.

## Build on Apple Silicon

Install requirements:

```sh
xcode-select --install
brew install cmake ninja sdl3
```

From the repository root:

```sh
cmake -S . -B build-macos -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_OSX_ARCHITECTURES=arm64 \
  -DCMAKE_PREFIX_PATH="$(brew --prefix sdl3)"

cmake --build build-macos --target MinecraftLCE_MetalProbe
./build-macos/MinecraftLCE_MetalProbe.app/Contents/MacOS/MinecraftLCE_MetalProbe
```

Run the source audit:

```sh
cmake --build build-macos --target macos_port_audit
open build-macos/macos-port-audit.md
```

Or run it directly:

```sh
python3 tools/macos_port_audit.py --root . --output macos-port-audit.md
```

## Important status

The CMake project intentionally does not compile the game yet. The Windows64 project depends on Direct3D 11/DXGI and Windows-only prebuilt libraries (4J Render, Iggy, Miles, etc.). The next step is to use the generated audit and then port the shared platform header/type boundary and build a small `Minecraft.World` compilation batch with Apple Clang.
