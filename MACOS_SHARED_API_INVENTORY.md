# Shared renderer and UI API inventory

Generated from shared client `.cpp`, `.h`, `.hpp`, and `.inl` files. Platform implementation directories and vendored Boost were excluded. Counts below are source occurrences, not distinct call sites at runtime.

## `RenderManager` / `C4JRender`

The shared client references these methods:

`BeginEvent`, `CBuffCall`, `CBuffCallCutOut`, `CBuffCallMultiple`, `CBuffClear`, `CBuffCreate`, `CBuffDeferredModeEnd`, `CBuffDeferredModeStart`, `CBuffDelete`, `CBuffEnd`, `CBuffLockStaticCreations`, `CBuffSize`, `CBuffStart`, `Clear`, `DrawVertices`, `DrawVerticesCutOut`, `EndEvent`, `InitialiseContext`, `InternalScreenCapture`, `IsHiDef`, `IsWidescreen`, `LoadTextureData`, `MatrixGet`, `MatrixMode`, `MatrixMult`, `MatrixOrthogonal`, `MatrixPerspective`, `MatrixPop`, `MatrixPush`, `MatrixRotate`, `MatrixScale`, `MatrixSetIdentity`, `MatrixTranslate`, `Present`, `SetCameraPosition`, `SetClearColour`, `Set_matrixDirty`, `StartFrame`, `StateSetAlphaFunc`, `StateSetAlphaTestEnable`, `StateSetBlendEnable`, `StateSetBlendFactor`, `StateSetBlendFunc`, `StateSetColour`, `StateSetDepthFunc`, `StateSetDepthMask`, `StateSetDepthSlopeAndBias`, `StateSetDepthTestEnable`, `StateSetEnableViewportClipPlanes`, `StateSetFaceCull`, `StateSetFaceCullCW`, `StateSetFogColour`, `StateSetFogDensity`, `StateSetFogEnable`, `StateSetFogFarDistance`, `StateSetFogMode`, `StateSetFogNearDistance`, `StateSetForceLOD`, `StateSetLightAmbientColour`, `StateSetLightColour`, `StateSetLightDirection`, `StateSetLightEnable`, `StateSetLightingEnable`, `StateSetLineWidth`, `StateSetStencil`, `StateSetTexGenCol`, `StateSetVertexTextureUV`, `StateSetViewport`, `StateSetWriteEnable`, `TextureBind`, `TextureBindVertex`, `TextureCreate`, `TextureData`, `TextureDataUpdate`, `TextureDynamicUpdateEnd`, `TextureDynamicUpdateStart`, `TextureFree`, `TextureGetTextureLevels`, `TextureSetParam`, `TextureSetTextureLevels`, `Tick`, and `UpdateGamma`.

The shared search also found `allocIOMem`, `FreeIOMem`, and methods outside the Windows64 header variant. Those need to be reconciled with the macOS-selected headers before the client can link.

## UI controller

`IUIController` declares 51 pure virtual methods in this checkout. The shared game calls this interface rather than the Windows UI controller directly. Relevant source files include `Minecraft.Client/Common/UI/IUIController.h`, `UIController.h`, `UIController.cpp`, and `Windows64/Windows64_UIController.h`.

The Windows `ConsoleUIController` derives from the shared `UIController`; its platform class stores D3D11 render-target and depth-target pointers and its implementation uses the Windows Iggy GDraw adapter. A macOS controller must implement the interface while avoiding that platform class and its D3D11 GDraw dependency.

## Initial Metal implementation coverage

The current `MetalFrameRenderer` provides device initialization, frame begin/end, a clear color, a depth target, and drawable presentation. It does not yet implement the game-facing `C4JRender` methods listed above or the 51-method UI interface.
