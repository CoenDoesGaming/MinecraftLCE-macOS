#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

#include "MetalFrameRenderer.h"

namespace {

struct RendererState {
    __strong id<MTLDevice> device;
    __strong id<MTLCommandQueue> queue;
    __strong CAMetalLayer *layer;
    __strong id<CAMetalDrawable> drawable;
    __strong id<MTLTexture> depthTexture;
    __strong id<MTLCommandBuffer> commandBuffer;
    __strong id<MTLRenderCommandEncoder> encoder;
    int width = 0;
    int height = 0;
};

id<MTLTexture> makeDepthTexture(id<MTLDevice> device, int width, int height) {
    MTLTextureDescriptor *descriptor =
        [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float
                                                            width:static_cast<NSUInteger>(width)
                                                           height:static_cast<NSUInteger>(height)
                                                        mipmapped:NO];
    descriptor.usage = MTLTextureUsageRenderTarget;
    descriptor.storageMode = MTLStorageModePrivate;
    return [device newTextureWithDescriptor:descriptor];
}

} // namespace

MetalFrameRenderer::MetalFrameRenderer() : implementation_(new RendererState) {}

MetalFrameRenderer::~MetalFrameRenderer() {
    shutdown();
    delete static_cast<RendererState *>(implementation_);
}

bool MetalFrameRenderer::initialize(void *metalLayer, std::string &error) {
    auto *state = static_cast<RendererState *>(implementation_);
    if (metalLayer == nullptr) {
        error = "Metal layer is null";
        return false;
    }
    state->layer = (__bridge CAMetalLayer *)metalLayer;
    state->device = MTLCreateSystemDefaultDevice();
    if (state->device == nil) {
        error = "MTLCreateSystemDefaultDevice returned nil";
        return false;
    }
    state->queue = [state->device newCommandQueue];
    if (state->queue == nil) {
        error = "could not create a Metal command queue";
        return false;
    }
    state->layer.device = state->device;
    state->layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
    state->layer.framebufferOnly = YES;
    state->layer.opaque = YES;
    state->layer.maximumDrawableCount = 3;
    return true;
}

void MetalFrameRenderer::shutdown() {
    auto *state = static_cast<RendererState *>(implementation_);
    if (state->encoder != nil) {
        [state->encoder endEncoding];
    }
    state->encoder = nil;
    state->commandBuffer = nil;
    state->drawable = nil;
    state->depthTexture = nil;
    state->queue = nil;
    state->device = nil;
    state->layer = nil;
    state->width = 0;
    state->height = 0;
}

void *MetalFrameRenderer::device() const {
    const auto *state = static_cast<const RendererState *>(implementation_);
    return (__bridge void *)state->device;
}

bool MetalFrameRenderer::beginFrame(int pixelWidth, int pixelHeight,
                                    float red, float green, float blue, float alpha,
                                    std::string &error) {
    auto *state = static_cast<RendererState *>(implementation_);
    if (state->device == nil || state->layer == nil) {
        error = "renderer is not initialized";
        return false;
    }
    if (pixelWidth <= 0 || pixelHeight <= 0) {
        error = "drawable size must be positive";
        return false;
    }
    if (state->encoder != nil) {
        error = "previous frame was not ended";
        return false;
    }
    if (state->width != pixelWidth || state->height != pixelHeight) {
        state->layer.drawableSize = CGSizeMake(pixelWidth, pixelHeight);
        state->depthTexture = makeDepthTexture(state->device, pixelWidth, pixelHeight);
        if (state->depthTexture == nil) {
            error = "could not allocate the Metal depth target";
            return false;
        }
        state->width = pixelWidth;
        state->height = pixelHeight;
    }

    state->drawable = [state->layer nextDrawable];
    if (state->drawable == nil) {
        error = "CAMetalLayer did not provide a drawable";
        return false;
    }
    MTLRenderPassDescriptor *pass = [MTLRenderPassDescriptor renderPassDescriptor];
    pass.colorAttachments[0].texture = state->drawable.texture;
    pass.colorAttachments[0].loadAction = MTLLoadActionClear;
    pass.colorAttachments[0].storeAction = MTLStoreActionStore;
    pass.colorAttachments[0].clearColor = MTLClearColorMake(red, green, blue, alpha);
    pass.depthAttachment.texture = state->depthTexture;
    pass.depthAttachment.loadAction = MTLLoadActionClear;
    pass.depthAttachment.storeAction = MTLStoreActionDontCare;
    pass.depthAttachment.clearDepth = 1.0;

    state->commandBuffer = [state->queue commandBuffer];
    if (state->commandBuffer == nil) {
        error = "could not create a Metal command buffer";
        state->drawable = nil;
        return false;
    }
    state->encoder = [state->commandBuffer renderCommandEncoderWithDescriptor:pass];
    if (state->encoder == nil) {
        error = "could not create a Metal render encoder";
        state->commandBuffer = nil;
        state->drawable = nil;
        return false;
    }
    return true;
}

void *MetalFrameRenderer::commandEncoder() const {
    const auto *state = static_cast<const RendererState *>(implementation_);
    return (__bridge void *)state->encoder;
}

void MetalFrameRenderer::endFrame() {
    auto *state = static_cast<RendererState *>(implementation_);
    if (state->encoder == nil || state->commandBuffer == nil || state->drawable == nil) {
        return;
    }
    [state->encoder endEncoding];
    [state->commandBuffer presentDrawable:state->drawable];
    [state->commandBuffer commit];
    state->encoder = nil;
    state->commandBuffer = nil;
    state->drawable = nil;
}

void MetalFrameRenderer::clear(float red, float green, float blue, float alpha) {
    auto *state = static_cast<RendererState *>(implementation_);
    if (state->encoder == nil || state->commandBuffer == nil || state->drawable == nil) return;
    [state->encoder endEncoding];
    MTLRenderPassDescriptor *pass = [MTLRenderPassDescriptor renderPassDescriptor];
    pass.colorAttachments[0].texture = state->drawable.texture;
    pass.colorAttachments[0].loadAction = MTLLoadActionClear;
    pass.colorAttachments[0].storeAction = MTLStoreActionStore;
    pass.colorAttachments[0].clearColor = MTLClearColorMake(red, green, blue, alpha);
    pass.depthAttachment.texture = state->depthTexture;
    pass.depthAttachment.loadAction = MTLLoadActionClear;
    pass.depthAttachment.storeAction = MTLStoreActionDontCare;
    pass.depthAttachment.clearDepth = 1.0;
    state->encoder = [state->commandBuffer renderCommandEncoderWithDescriptor:pass];
}
