#pragma once

#include <string>

// Objective-C objects are passed as opaque pointers so game-facing C++ headers
// do not need to include AppKit, Metal, or Windows graphics types.
class MetalFrameRenderer {
public:
    MetalFrameRenderer();
    ~MetalFrameRenderer();

    MetalFrameRenderer(const MetalFrameRenderer &) = delete;
    MetalFrameRenderer &operator=(const MetalFrameRenderer &) = delete;

    bool initialize(void *metalLayer, std::string &error);
    void shutdown();
    void *device() const;
    bool beginFrame(int pixelWidth, int pixelHeight,
                    float red, float green, float blue, float alpha,
                    std::string &error);
    void *commandEncoder() const;
    void endFrame();
    void clear(float red, float green, float blue, float alpha);

private:
    void *implementation_;
};
