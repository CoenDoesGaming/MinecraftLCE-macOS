# macOS renderer port map

This note records the renderer integration points found in the existing client and the incremental Metal work. It is a working map, not a design commitment.

## What the game expects

Shared client code calls a global `RenderManager` through the `C4JRender` API declared in `Minecraft.Client/Windows64/4JLibs/inc/4J_Render.h`. The Windows64 implementation is supplied as prebuilt 4J libraries; this checkout has the API header and libraries, but no `C4JRender` implementation source.

The API groups into these jobs:

- Frame and presentation: `Initialise`, `InitialiseContext`, `StartFrame`, `Present`, `Clear`, `SetClearColour`.
- Geometry: `DrawVertices`, `DrawVertexBuffer`, command buffers, matrices, viewport and render state.
- Textures: create, upload, update, bind, read and save.
- Game and platform support: gamma, capture, suspend/resume, stats and conditional rendering.

The shared client uses methods from all four groups. A Metal implementation will need to cover the API expected by the selected game sources, not only create a window and present a frame.

## Windows-specific connections

- [`Windows64_Minecraft.cpp`](Minecraft.Client/Windows64/Windows64_Minecraft.cpp) creates a Win32 window and D3D11 device, initializes `RenderManager`, and drives the game loop.
- [`4J_Render.h`](Minecraft.Client/Windows64/4JLibs/inc/4J_Render.h) exposes D3D11 types in the renderer API, including `ID3D11Device`, `IDXGISwapChain`, `ID3D11Buffer`, and `ID3D11ShaderResourceView`.
- [`Windows64_UIController.h`](Minecraft.Client/Windows64/Windows64_UIController.h) passes D3D11 device, context, render target and depth target into the UI controller.
- [`Common/UI/UIController.cpp`](Minecraft.Client/Common/UI/UIController.cpp) calls the D3D11 GDraw adapter. The Windows adapter source is under `Windows64/Iggy/gdraw`; the macOS target will need a Metal-capable UI path as well.
- [`Tesselator.cpp`](Minecraft.Client/Tesselator.cpp) sends game geometry to `RenderManager.DrawVertices`; [`Textures.cpp`](Minecraft.Client/Textures.cpp) uploads game textures through `RenderManager`.

## Build order

1. Define macOS-safe renderer and UI entry points without changing the Windows headers or project files.
2. Make a Metal device, drawable and frame lifecycle work in those macOS entry points.
3. Add texture upload and the vertex formats used by `Tesselator`.
4. Add the game render states, matrices, lighting, fog and viewport behavior used by world and entity rendering.
5. Connect the UI through a Metal GDraw implementation or a compatible replacement for the calls used by the UI controller.
6. Replace Windows startup with a macOS application loop that initializes the shared game and pumps input, update and render.

The first useful renderer milestone is a frame that can be cleared and presented through the new macOS renderer entry point. It validates the device and ownership boundary. It does not yet prove that the game can draw. The next milestone after that is `DrawVertices` plus texture upload, because those are the path from `Tesselator` and `Textures` into world geometry.

## Evidence and limits

`MetalFrameRenderer` now owns the Metal device, drawable, depth target, command buffer and clear/present lifecycle; the standalone textured-block probe uses it. The ARM64 probe target compiles. It is still not linked to the game. The initial audit counted 705 files with Windows/Win32 matches and 30 with Direct3D/DXGI matches across both trees; those counts include vendored and platform-specific code. They are a search aid, not a count of files that all need porting.
