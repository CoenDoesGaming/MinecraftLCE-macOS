#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#include <simd/simd.h>

#include "MetalRenderManager.h"

#include <algorithm>
#include <cstring>

namespace {
constexpr const char *kBasicShader = R"MSL(
#include <metal_stdlib>
using namespace metal;
struct Out { float4 position [[position]]; };
vertex Out vmain(const device float3 *p [[buffer(0)]], constant float4x4 &mvp [[buffer(1)]], uint id [[vertex_id]]) {
    Out o; o.position = mvp * float4(p[id], 1.0); return o;
}
fragment float4 fmain() { return float4(0.9, 0.9, 0.9, 1.0); }
)MSL";

simd_float4x4 toMatrix(const float *m) {
    simd_float4x4 result;
    std::memcpy(&result, m, sizeof(result));
    return result;
}
}

bool MetalRenderManager::initialize(void *metalLayer, std::string &error) {
    matrixSetIdentity();
    return frameRenderer_.initialize(metalLayer, error);
}

bool MetalRenderManager::beginFrame(int width, int height, const float clearColor[4],
                                    std::string &error) {
    width_ = width;
    height_ = height;
    return frameRenderer_.beginFrame(width, height, clearColor[0], clearColor[1],
                                     clearColor[2], clearColor[3], error);
}

void MetalRenderManager::endFrame() { frameRenderer_.endFrame(); }
void MetalRenderManager::clear(float red, float green, float blue, float alpha) {
    frameRenderer_.clear(red, green, blue, alpha);
}

void MetalRenderManager::setViewport(float x, float y, float width, float height,
                                     float minDepth, float maxDepth) {
    auto encoder = (__bridge id<MTLRenderCommandEncoder>)frameRenderer_.commandEncoder();
    if (encoder != nil) {
        [encoder setViewport:(MTLViewport){x, y, width, height, minDepth, maxDepth}];
    }
}

void MetalRenderManager::setScissor(int x, int y, int width, int height) {
    scissorX_ = x; scissorY_ = y; scissorWidth_ = width; scissorHeight_ = height;
    auto encoder = (__bridge id<MTLRenderCommandEncoder>)frameRenderer_.commandEncoder();
    if (scissorEnabled_ && encoder != nil && width > 0 && height > 0) {
        [encoder setScissorRect:(MTLScissorRect){static_cast<NSUInteger>(std::max(x, 0)),
                                                static_cast<NSUInteger>(std::max(y, 0)),
                                                static_cast<NSUInteger>(width),
                                                static_cast<NSUInteger>(height)}];
    }
}

void MetalRenderManager::setScissorEnabled(bool enabled) {
    scissorEnabled_ = enabled;
    auto encoder = (__bridge id<MTLRenderCommandEncoder>)frameRenderer_.commandEncoder();
    if (encoder == nil) return;
    if (enabled) setScissor(scissorX_, scissorY_, scissorWidth_, scissorHeight_);
    else if (width_ > 0 && height_ > 0)
        [encoder setScissorRect:(MTLScissorRect){0, 0, static_cast<NSUInteger>(width_), static_cast<NSUInteger>(height_)}];
}
void MetalRenderManager::matrixMode(int mode) { matrixMode_ = mode; }
void MetalRenderManager::matrixSetIdentity() {
    matrix_.fill(0.0f);
    matrix_[0] = matrix_[5] = matrix_[10] = matrix_[15] = 1.0f;
}
void MetalRenderManager::matrixPush() { matrixStack_.push_back(matrix_); }
void MetalRenderManager::matrixPop() {
    if (!matrixStack_.empty()) { matrix_ = matrixStack_.back(); matrixStack_.pop_back(); }
}
void MetalRenderManager::matrixMult(const float m[16]) {
    const auto lhs = toMatrix(matrix_.data());
    const auto rhs = toMatrix(m);
    const auto product = simd_mul(lhs, rhs);
    std::memcpy(matrix_.data(), &product, sizeof(product));
}
const float *MetalRenderManager::matrixGet() const { return matrix_.data(); }

int MetalRenderManager::textureCreate() {
    textures_.push_back(nullptr);
    return static_cast<int>(textures_.size() - 1);
}
void MetalRenderManager::textureFree(int handle) {
    if (handle >= 0 && static_cast<std::size_t>(handle) < textures_.size()) {
        if (textures_[handle]) CFRelease(reinterpret_cast<CFTypeRef>(textures_[handle]));
        textures_[handle] = nullptr;
        if (boundTexture_ == handle) boundTexture_ = -1;
    }
}
bool MetalRenderManager::textureData(int handle, int width, int height, const void *bytes) {
    if (handle < 0 || static_cast<std::size_t>(handle) >= textures_.size() ||
        width <= 0 || height <= 0 || bytes == nullptr) return false;
    id<MTLDevice> device = (__bridge id<MTLDevice>)frameRenderer_.device();
    MTLTextureDescriptor *descriptor = [MTLTextureDescriptor
        texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                      width:static_cast<NSUInteger>(width)
                                     height:static_cast<NSUInteger>(height)
                                  mipmapped:NO];
    descriptor.usage = MTLTextureUsageShaderRead;
    id<MTLTexture> texture = [device newTextureWithDescriptor:descriptor];
    if (texture == nil) return false;
    [texture replaceRegion:MTLRegionMake2D(0, 0, width, height) mipmapLevel:0
                 withBytes:bytes bytesPerRow:static_cast<NSUInteger>(width) * 4];
    if (textures_[handle]) CFRelease(reinterpret_cast<CFTypeRef>(textures_[handle]));
    textures_[handle] = (__bridge_retained void *)texture;
    return true;
}
bool MetalRenderManager::textureBind(int handle) {
    if (handle < 0 || static_cast<std::size_t>(handle) >= textures_.size() || !textures_[handle])
        return false;
    boundTexture_ = handle;
    return true;
}

void MetalRenderManager::drawTriangles(const float *positions, std::size_t vertexCount) {
    auto encoder = (__bridge id<MTLRenderCommandEncoder>)frameRenderer_.commandEncoder();
    auto device = (__bridge id<MTLDevice>)frameRenderer_.device();
    if (encoder == nil || device == nil || positions == nullptr || vertexCount < 3) return;
    NSError *error = nil;
    NSString *source = [NSString stringWithUTF8String:kBasicShader];
    id<MTLLibrary> library = [device newLibraryWithSource:source options:nil error:&error];
    if (library == nil) return;
    MTLRenderPipelineDescriptor *descriptor = [MTLRenderPipelineDescriptor new];
    descriptor.vertexFunction = [library newFunctionWithName:@"vmain"];
    descriptor.fragmentFunction = [library newFunctionWithName:@"fmain"];
    descriptor.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
    descriptor.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
    id<MTLRenderPipelineState> pipeline = [device newRenderPipelineStateWithDescriptor:descriptor error:&error];
    if (pipeline == nil) return;
    id<MTLBuffer> buffer = [device newBufferWithBytes:positions
                                               length:vertexCount * 3 * sizeof(float)
                                              options:MTLResourceStorageModeShared];
    if (buffer == nil) return;
    [encoder setRenderPipelineState:pipeline];
    [encoder setVertexBuffer:buffer offset:0 atIndex:0];
    [encoder setVertexBytes:matrix_.data() length:matrix_.size() * sizeof(float) atIndex:1];
    [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:vertexCount];
}
void *MetalRenderManager::commandEncoder() const { return frameRenderer_.commandEncoder(); }
void *MetalRenderManager::device() const { return frameRenderer_.device(); }
