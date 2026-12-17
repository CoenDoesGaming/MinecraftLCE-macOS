#include "stdafx.h"
#include "Windows64/4JLibs/inc/4J_Render.h"
#include "MetalRenderManager.h"
#include "MacOS_C4JRender.h"

#include <string>

namespace {
MetalRenderManager g_metalRenderManager;
void *g_metalLayer = nullptr;
int g_width = 1280;
int g_height = 720;
float g_clearColor[4] = {0.0f, 0.0f, 0.0f, 1.0f};
int g_currentTexture = -1;
}

C4JRender RenderManager;

void MacOS_C4JRender_SetLayer(void *layer, int pixelWidth, int pixelHeight) {
    g_metalLayer = layer;
    if (pixelWidth > 0) g_width = pixelWidth;
    if (pixelHeight > 0) g_height = pixelHeight;
}

void C4JRender::Initialise(ID3D11Device *, IDXGISwapChain *) {
    if (!g_metalLayer) return;
    std::string error;
    g_metalRenderManager.initialize(g_metalLayer, error);
}
void C4JRender::InitialiseContext() {}
void C4JRender::StartFrame() {
    std::string error;
    g_metalRenderManager.beginFrame(g_width, g_height, g_clearColor, error);
}
void C4JRender::Present() { g_metalRenderManager.endFrame(); }
void C4JRender::Clear(int, D3D11_RECT *) {
    g_metalRenderManager.clear(g_clearColor[0], g_clearColor[1], g_clearColor[2], g_clearColor[3]);
}
void C4JRender::SetClearColour(const float color[4]) {
    for (int i = 0; i < 4; ++i) g_clearColor[i] = color[i];
}
void C4JRender::MatrixTranslate(float, float, float) {}
void C4JRender::MatrixRotate(float, float, float, float) {}
void C4JRender::MatrixScale(float, float, float) {}
void C4JRender::MatrixPerspective(float, float, float, float) {}
void C4JRender::MatrixOrthogonal(float, float, float, float, float, float) {}
void C4JRender::DoScreenGrabOnNextPresent() {}
void C4JRender::CaptureThumbnail(ImageFileBuffer *) {}
void C4JRender::CaptureScreen(ImageFileBuffer *, XSOCIAL_PREVIEWIMAGE *) {}
void C4JRender::BeginConditionalSurvey(int) {}
void C4JRender::EndConditionalSurvey() {}
void C4JRender::BeginConditionalRendering(int) {}
void C4JRender::EndConditionalRendering() {}
void C4JRender::DrawVertexBuffer(ePrimitiveType, int, ID3D11Buffer *, eVertexType, ePixelShaderType) {}
void C4JRender::CBuffLockStaticCreations() {}
int C4JRender::CBuffCreate(int) { static int next = 1; return next++; }
void C4JRender::CBuffDelete(int, int) {}
void C4JRender::CBuffTick() {}
void C4JRender::MatrixMode(int mode) { g_metalRenderManager.matrixMode(mode); }
void C4JRender::MatrixSetIdentity() { g_metalRenderManager.matrixSetIdentity(); }
void C4JRender::MatrixPush() { g_metalRenderManager.matrixPush(); }
void C4JRender::MatrixPop() { g_metalRenderManager.matrixPop(); }
void C4JRender::MatrixMult(float *matrix) { g_metalRenderManager.matrixMult(matrix); }
const float *C4JRender::MatrixGet(int) { return g_metalRenderManager.matrixGet(); }
void C4JRender::Set_matrixDirty() {}
int C4JRender::TextureCreate() { return g_metalRenderManager.textureCreate(); }
void C4JRender::TextureFree(int handle) { g_metalRenderManager.textureFree(handle); }
void C4JRender::TextureBind(int handle) { g_currentTexture = g_metalRenderManager.textureBind(handle) ? handle : -1; }
void C4JRender::TextureBindVertex(int handle) { TextureBind(handle); }
void C4JRender::TextureData(int width, int height, void *bytes, int, eTextureFormat) {
    if (g_currentTexture >= 0) g_metalRenderManager.textureData(g_currentTexture, width, height, bytes);
}
void C4JRender::TextureDataUpdate(int, int, int width, int height, void *bytes, int) {
    if (g_currentTexture >= 0) g_metalRenderManager.textureData(g_currentTexture, width, height, bytes);
}
void C4JRender::StateSetViewport(eViewportType) {
    g_metalRenderManager.setViewport(0, 0, static_cast<float>(g_width), static_cast<float>(g_height));
}
bool C4JRender::IsHiDef() { return true; }
bool C4JRender::IsWidescreen() { return true; }
void C4JRender::DrawVertices(ePrimitiveType, int, void *, eVertexType, ePixelShaderType) {}
void C4JRender::CBuffStart(int, bool) {}
void C4JRender::CBuffEnd() {}
void C4JRender::CBuffClear(int) {}
void C4JRender::CBuffDeferredModeStart() {}
void C4JRender::CBuffDeferredModeEnd() {}
bool C4JRender::CBuffCall(int, bool) { return false; }
int C4JRender::CBuffSize(int) { return 0; }
HRESULT C4JRender::LoadTextureData(const char *, D3DXIMAGE_INFO *, int **) { return static_cast<HRESULT>(-1); }
HRESULT C4JRender::LoadTextureData(BYTE *, DWORD, D3DXIMAGE_INFO *, int **) { return static_cast<HRESULT>(-1); }
int C4JRender::TextureGetTextureLevels() { return 1; }
void C4JRender::TextureSetParam(int, int) {}
void C4JRender::TextureDynamicUpdateStart() {}
void C4JRender::TextureDynamicUpdateEnd() {}
HRESULT C4JRender::SaveTextureData(const char *, D3DXIMAGE_INFO *, int *) { return static_cast<HRESULT>(-1); }
HRESULT C4JRender::SaveTextureDataToMemory(void *, int, int *, int, int, int *) { return static_cast<HRESULT>(-1); }
void C4JRender::TextureGetStats() {}
ID3D11ShaderResourceView *C4JRender::TextureGetTexture(int) { return nullptr; }
void C4JRender::StateSetColour(float, float, float, float) {}
void C4JRender::StateSetDepthMask(bool) {}
void C4JRender::StateSetBlendEnable(bool) {}
void C4JRender::StateSetBlendFunc(int, int) {}
void C4JRender::StateSetAlphaFunc(int, float) {}
void C4JRender::StateSetDepthFunc(int) {}
void C4JRender::StateSetFaceCull(bool) {}
void C4JRender::StateSetFaceCullCW(bool) {}
void C4JRender::StateSetLineWidth(float) {}
void C4JRender::StateSetWriteEnable(bool, bool, bool, bool) {}
void C4JRender::StateSetDepthTestEnable(bool) {}
void C4JRender::StateSetAlphaTestEnable(bool) {}
void C4JRender::StateSetDepthSlopeAndBias(float, float) {}
void C4JRender::StateSetFogEnable(bool) {}
void C4JRender::StateSetFogMode(int) {}
void C4JRender::StateSetFogNearDistance(float) {}
void C4JRender::StateSetFogFarDistance(float) {}
void C4JRender::StateSetFogDensity(float) {}
void C4JRender::StateSetFogColour(float, float, float) {}
void C4JRender::StateSetLightingEnable(bool) {}
void C4JRender::StateSetVertexTextureUV(float, float) {}
void C4JRender::StateSetLightColour(int, float, float, float) {}
void C4JRender::StateSetLightAmbientColour(float, float, float) {}
void C4JRender::StateSetLightDirection(int, float, float, float) {}
void C4JRender::StateSetLightEnable(int, bool) {}
void C4JRender::StateSetEnableViewportClipPlanes(bool) {}
void C4JRender::StateSetTexGenCol(int, float, float, float, float, bool) {}
void C4JRender::StateSetStencil(int, uint8_t, uint8_t, uint8_t) {}
void C4JRender::StateSetForceLOD(int) {}
void C4JRender::Suspend() {}
bool C4JRender::Suspended() { return false; }
void C4JRender::Resume() {}
void C4JRender::TextureSetTextureLevels(int) {}
void C4JRender::StateSetBlendFactor(unsigned int) {}
void C4JRender::Tick() {}
void C4JRender::UpdateGamma(unsigned short) {}
void C4JRender::BeginEvent(LPCWSTR) {}
void C4JRender::EndEvent() {}
