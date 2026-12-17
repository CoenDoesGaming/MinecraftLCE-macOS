# macOS platform work area

This directory is additive. Existing Windows, Xbox 360, PS3, PS Vita and other console implementations remain untouched.

## Stage 1

`Metal/MetalBootstrap.mm` is the SDL3 + Metal probe that was already built and run successfully on the target Apple Silicon Mac. It is now built from the repository's top-level CMake project as `MinecraftLCE_MetalProbe.app`.

This probe validates the macOS toolchain and graphics path only. It is **not yet the Minecraft client** and does not link `Minecraft.World`, the legacy 4J libraries, Iggy, or Miles.

## Planned platform modules

The intended architecture-preserving port will add native implementations behind the existing shared game architecture. Candidate modules, to be designed only after interface inspection, include:

- `MacOS_App.mm` — application lifecycle and SDL3 window/event loop.
- `MacOS_Input.cpp` — SDL3 keyboard, mouse and controller mapping.
- `MacOS_Audio.cpp` — native audio adapter.
- `MacOS_Network.cpp` — POSIX/BSD socket adapter.
- `Metal/` — native renderer, resources, shaders and presentation.

Do not add placeholder implementations of the legacy 4J interfaces yet. The Windows64 `4J_Render_PC.lib`, Iggy `.lib` files and Miles `.lib` files are Windows binaries and cannot be linked into an arm64 macOS app.
