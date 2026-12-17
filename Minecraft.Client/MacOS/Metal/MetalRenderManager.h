#pragma once

#include "MetalFrameRenderer.h"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

// Portable game-facing subset for macOS. It intentionally uses opaque handles
// instead of D3D11 types; Windows continues to use its original C4JRender API.
class MetalRenderManager {
public:
    bool initialize(void *metalLayer, std::string &error);
    bool beginFrame(int width, int height, const float clearColor[4], std::string &error);
    void endFrame();
    void clear(float red, float green, float blue, float alpha);
    void setViewport(float x, float y, float width, float height,
                     float minDepth = 0.0f, float maxDepth = 1.0f);
    void setScissor(int x, int y, int width, int height);
    void setScissorEnabled(bool enabled);

    void matrixMode(int mode);
    void matrixSetIdentity();
    void matrixPush();
    void matrixPop();
    void matrixMult(const float matrix[16]);
    const float *matrixGet() const;

    int textureCreate();
    void textureFree(int handle);
    bool textureData(int handle, int width, int height, const void *rgbaBytes);
    bool textureBind(int handle);
    void drawTriangles(const float *positions, std::size_t vertexCount);

    void *commandEncoder() const;
    void *device() const;

private:
    MetalFrameRenderer frameRenderer_;
    std::array<float, 16> matrix_{};
    std::vector<std::array<float, 16>> matrixStack_;
    std::vector<void *> textures_;
    int matrixMode_ = 0;
    int boundTexture_ = -1;
    int width_ = 0;
    int height_ = 0;
    bool scissorEnabled_ = false;
    int scissorX_ = 0, scissorY_ = 0, scissorWidth_ = 0, scissorHeight_ = 0;
};
