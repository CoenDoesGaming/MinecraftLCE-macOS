#import <AppKit/AppKit.h>
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_metal.h>

#include "MetalFrameRenderer.h"

#include <simd/simd.h>

#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace {

constexpr int kTextureSize = 16;
constexpr float kHalfExtent = 0.75f;

struct Vertex {
    float position[3];
    float uv[2];
    float tint[3];
};
static_assert(sizeof(Vertex) == sizeof(float) * 8);

struct Uniforms {
    simd_float4x4 mvp;
};

const char *kMetalShaderSource = R"MSL(
#include <metal_stdlib>
using namespace metal;

struct VertexIn {
    float3 position [[attribute(0)]];
    float2 uv       [[attribute(1)]];
    float3 tint     [[attribute(2)]];
};

struct VertexOut {
    float4 position [[position]];
    float2 uv;
    float3 tint;
};

struct Uniforms {
    float4x4 mvp;
};

vertex VertexOut vertex_main(VertexIn in [[stage_in]],
                             constant Uniforms &uniforms [[buffer(1)]]) {
    VertexOut out;
    out.position = uniforms.mvp * float4(in.position, 1.0);
    out.uv = in.uv;
    out.tint = in.tint;
    return out;
}

fragment float4 fragment_main(VertexOut in [[stage_in]],
                              texture2d<float> colorTexture [[texture(0)]],
                              sampler colorSampler [[sampler(0)]]) {
    const float4 texel = colorTexture.sample(colorSampler, in.uv);
    return float4(texel.rgb * in.tint, texel.a);
}
)MSL";

[[noreturn]] void fail(const char *message) {
    std::fprintf(stderr, "MinecraftMetalBootstrap: %s\n", message);
    std::exit(EXIT_FAILURE);
}

[[noreturn]] void failSDL(const char *operation) {
    std::fprintf(stderr, "MinecraftMetalBootstrap: %s failed: %s\n",
                 operation, SDL_GetError());
    std::exit(EXIT_FAILURE);
}

simd_float4x4 makeRotationX(float angle) {
    const float c = std::cos(angle);
    const float s = std::sin(angle);
    simd_float4x4 m = matrix_identity_float4x4;
    m.columns[1] = simd_make_float4(0.0f, c, s, 0.0f);
    m.columns[2] = simd_make_float4(0.0f, -s, c, 0.0f);
    return m;
}

simd_float4x4 makeRotationY(float angle) {
    const float c = std::cos(angle);
    const float s = std::sin(angle);
    simd_float4x4 m = matrix_identity_float4x4;
    m.columns[0] = simd_make_float4(c, 0.0f, -s, 0.0f);
    m.columns[2] = simd_make_float4(s, 0.0f, c, 0.0f);
    return m;
}

simd_float4x4 makeTranslation(float x, float y, float z) {
    simd_float4x4 m = matrix_identity_float4x4;
    m.columns[3] = simd_make_float4(x, y, z, 1.0f);
    return m;
}

simd_float4x4 makePerspective(float fovY, float aspect, float nearZ, float farZ) {
    const float yScale = 1.0f / std::tan(fovY * 0.5f);
    const float xScale = yScale / aspect;
    simd_float4x4 m = {};
    m.columns[0] = simd_make_float4(xScale, 0.0f, 0.0f, 0.0f);
    m.columns[1] = simd_make_float4(0.0f, yScale, 0.0f, 0.0f);
    // Right-handed projection with Metal's 0..1 depth range.
    m.columns[2] = simd_make_float4(0.0f, 0.0f,
                                    farZ / (nearZ - farZ), -1.0f);
    m.columns[3] = simd_make_float4(0.0f, 0.0f,
                                    (nearZ * farZ) / (nearZ - farZ), 0.0f);
    return m;
}

void appendFace(std::vector<Vertex> &vertices,
                const std::array<float, 3> &p0,
                const std::array<float, 3> &p1,
                const std::array<float, 3> &p2,
                const std::array<float, 3> &p3,
                const std::array<float, 3> &tint,
                bool grassTop) {
    const float v0 = grassTop ? 0.0f : 0.5f;
    const float v1 = grassTop ? 0.5f : 1.0f;
    const Vertex face[6] = {
        {{p0[0], p0[1], p0[2]}, {0.0f, v0}, {tint[0], tint[1], tint[2]}},
        {{p1[0], p1[1], p1[2]}, {1.0f, v0}, {tint[0], tint[1], tint[2]}},
        {{p2[0], p2[1], p2[2]}, {1.0f, v1}, {tint[0], tint[1], tint[2]}},
        {{p0[0], p0[1], p0[2]}, {0.0f, v0}, {tint[0], tint[1], tint[2]}},
        {{p2[0], p2[1], p2[2]}, {1.0f, v1}, {tint[0], tint[1], tint[2]}},
        {{p3[0], p3[1], p3[2]}, {0.0f, v1}, {tint[0], tint[1], tint[2]}},
    };
    vertices.insert(vertices.end(), std::begin(face), std::end(face));
}

std::vector<Vertex> makeCubeVertices() {
    const float h = kHalfExtent;
    std::vector<Vertex> vertices;
    vertices.reserve(36);

    // Front (+Z), back (-Z), right (+X), left (-X), top (+Y), bottom (-Y).
    appendFace(vertices, {-h,-h, h}, { h,-h, h}, { h, h, h}, {-h, h, h},
               {0.82f, 0.82f, 0.82f}, false);
    appendFace(vertices, { h,-h,-h}, {-h,-h,-h}, {-h, h,-h}, { h, h,-h},
               {0.62f, 0.62f, 0.62f}, false);
    appendFace(vertices, { h,-h, h}, { h,-h,-h}, { h, h,-h}, { h, h, h},
               {0.72f, 0.72f, 0.72f}, false);
    appendFace(vertices, {-h,-h,-h}, {-h,-h, h}, {-h, h, h}, {-h, h,-h},
               {0.76f, 0.76f, 0.76f}, false);
    appendFace(vertices, {-h, h, h}, { h, h, h}, { h, h,-h}, {-h, h,-h},
               {1.0f, 1.0f, 1.0f}, true);
    appendFace(vertices, {-h,-h,-h}, { h,-h,-h}, { h,-h, h}, {-h,-h, h},
               {0.55f, 0.55f, 0.55f}, false);
    return vertices;
}

id<MTLTexture> makeGrassBlockTexture(id<MTLDevice> device) {
    MTLTextureDescriptor *descriptor =
        [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                            width:kTextureSize
                                                           height:kTextureSize
                                                        mipmapped:NO];
    descriptor.usage = MTLTextureUsageShaderRead;
    descriptor.storageMode = MTLStorageModeShared;

    id<MTLTexture> texture = [device newTextureWithDescriptor:descriptor];
    if (texture == nil) {
        fail("could not allocate the procedural test texture");
    }

    std::array<uint8_t, kTextureSize * kTextureSize * 4> pixels{};
    for (int y = 0; y < kTextureSize; ++y) {
        for (int x = 0; x < kTextureSize; ++x) {
            const unsigned noise = static_cast<unsigned>((x * 37 + y * 19 + x * y * 3) % 23);
            uint8_t r, g, b;
            if (y < 8) {
                r = static_cast<uint8_t>(68 + noise / 3);
                g = static_cast<uint8_t>(126 + noise * 2);
                b = static_cast<uint8_t>(43 + noise / 4);
            } else if (y == 8) {
                r = 81; g = 139; b = 43;
            } else if (y == 9) {
                r = 113; g = 91; b = 54;
            } else {
                r = static_cast<uint8_t>(112 + noise * 2);
                g = static_cast<uint8_t>(75 + noise);
                b = static_cast<uint8_t>(43 + noise / 2);
            }
            const size_t offset = static_cast<size_t>((y * kTextureSize + x) * 4);
            pixels[offset + 0] = r;
            pixels[offset + 1] = g;
            pixels[offset + 2] = b;
            pixels[offset + 3] = 255;
        }
    }

    [texture replaceRegion:MTLRegionMake2D(0, 0, kTextureSize, kTextureSize)
               mipmapLevel:0
                 withBytes:pixels.data()
               bytesPerRow:kTextureSize * 4];
    return texture;
}

id<MTLDepthStencilState> makeDepthState(id<MTLDevice> device) {
    MTLDepthStencilDescriptor *descriptor = [MTLDepthStencilDescriptor new];
    descriptor.depthCompareFunction = MTLCompareFunctionLess;
    descriptor.depthWriteEnabled = YES;
    id<MTLDepthStencilState> state = [device newDepthStencilStateWithDescriptor:descriptor];
    if (state == nil) {
        fail("could not create Metal depth state");
    }
    return state;
}

id<MTLRenderPipelineState> makePipeline(id<MTLDevice> device) {
    NSError *error = nil;
    NSString *source = [NSString stringWithUTF8String:kMetalShaderSource];
    id<MTLLibrary> library = [device newLibraryWithSource:source options:nil error:&error];
    if (library == nil) {
        std::fprintf(stderr, "Metal shader compilation failed: %s\n",
                     error.localizedDescription.UTF8String ?: "unknown error");
        std::exit(EXIT_FAILURE);
    }

    id<MTLFunction> vertexFunction = [library newFunctionWithName:@"vertex_main"];
    id<MTLFunction> fragmentFunction = [library newFunctionWithName:@"fragment_main"];
    if (vertexFunction == nil || fragmentFunction == nil) {
        fail("Metal shader entry points were not found");
    }

    MTLVertexDescriptor *vertexDescriptor = [MTLVertexDescriptor vertexDescriptor];
    vertexDescriptor.attributes[0].format = MTLVertexFormatFloat3;
    vertexDescriptor.attributes[0].offset = offsetof(Vertex, position);
    vertexDescriptor.attributes[0].bufferIndex = 0;
    vertexDescriptor.attributes[1].format = MTLVertexFormatFloat2;
    vertexDescriptor.attributes[1].offset = offsetof(Vertex, uv);
    vertexDescriptor.attributes[1].bufferIndex = 0;
    vertexDescriptor.attributes[2].format = MTLVertexFormatFloat3;
    vertexDescriptor.attributes[2].offset = offsetof(Vertex, tint);
    vertexDescriptor.attributes[2].bufferIndex = 0;
    vertexDescriptor.layouts[0].stride = sizeof(Vertex);
    vertexDescriptor.layouts[0].stepFunction = MTLVertexStepFunctionPerVertex;

    MTLRenderPipelineDescriptor *descriptor = [MTLRenderPipelineDescriptor new];
    descriptor.vertexFunction = vertexFunction;
    descriptor.fragmentFunction = fragmentFunction;
    descriptor.vertexDescriptor = vertexDescriptor;
    descriptor.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
    descriptor.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;

    id<MTLRenderPipelineState> pipeline =
        [device newRenderPipelineStateWithDescriptor:descriptor error:&error];
    if (pipeline == nil) {
        std::fprintf(stderr, "Metal pipeline creation failed: %s\n",
                     error.localizedDescription.UTF8String ?: "unknown error");
        std::exit(EXIT_FAILURE);
    }
    return pipeline;
}

} // namespace

int main(int, char **) {
    @autoreleasepool {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            failSDL("SDL_Init");
        }

        SDL_Window *window = SDL_CreateWindow(
            "Minecraft Metal Bootstrap — Grass Block",
            1280,
            800,
            SDL_WINDOW_METAL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
        if (window == nullptr) {
            failSDL("SDL_CreateWindow");
        }

        SDL_MetalView metalView = SDL_Metal_CreateView(window);
        if (metalView == nullptr) {
            failSDL("SDL_Metal_CreateView");
        }

        CAMetalLayer *layer = (__bridge CAMetalLayer *)SDL_Metal_GetLayer(metalView);
        if (layer == nil) {
            fail("SDL did not provide a CAMetalLayer");
        }
        MetalFrameRenderer renderer;
        std::string rendererError;
        if (!renderer.initialize((__bridge void *)layer, rendererError)) {
            std::fprintf(stderr, "Metal renderer initialization failed: %s\n", rendererError.c_str());
            std::exit(EXIT_FAILURE);
        }
        id<MTLDevice> device = (__bridge id<MTLDevice>)renderer.device();

        id<MTLRenderPipelineState> pipeline = makePipeline(device);
        id<MTLDepthStencilState> depthState = makeDepthState(device);
        id<MTLTexture> grassTexture = makeGrassBlockTexture(device);

        const std::vector<Vertex> vertices = makeCubeVertices();
        id<MTLBuffer> vertexBuffer =
            [device newBufferWithBytes:vertices.data()
                                length:vertices.size() * sizeof(Vertex)
                               options:MTLResourceStorageModeShared];
        if (vertexBuffer == nil) {
            fail("could not allocate the cube vertex buffer");
        }

        MTLSamplerDescriptor *samplerDescriptor = [MTLSamplerDescriptor new];
        samplerDescriptor.minFilter = MTLSamplerMinMagFilterNearest;
        samplerDescriptor.magFilter = MTLSamplerMinMagFilterNearest;
        samplerDescriptor.sAddressMode = MTLSamplerAddressModeClampToEdge;
        samplerDescriptor.tAddressMode = MTLSamplerAddressModeClampToEdge;
        id<MTLSamplerState> sampler = [device newSamplerStateWithDescriptor:samplerDescriptor];
        if (sampler == nil) {
            fail("could not create the texture sampler");
        }

        bool running = true;
        auto previousFrame = std::chrono::steady_clock::now();
        float rotation = 0.0f;

        std::printf("Metal device: %s\n", device.name.UTF8String ?: "(unknown)");
        std::printf("Renderer bootstrap running. Close the window to exit.\n");

        while (running) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    running = false;
                }
            }
            if (!running) {
                break;
            }

            int pixelWidth = 0;
            int pixelHeight = 0;
            SDL_GetWindowSizeInPixels(window, &pixelWidth, &pixelHeight);
            if (pixelWidth <= 0 || pixelHeight <= 0) {
                SDL_Delay(10);
                continue;
            }

            const auto now = std::chrono::steady_clock::now();
            const std::chrono::duration<float> elapsed = now - previousFrame;
            previousFrame = now;
            rotation += elapsed.count() * 0.8f;

            @autoreleasepool {
                if (!renderer.beginFrame(pixelWidth, pixelHeight, 0.38f, 0.62f, 0.86f, 1.0f,
                                         rendererError)) {
                    if (rendererError == "CAMetalLayer did not provide a drawable") {
                        SDL_Delay(1);
                        continue;
                    }
                    std::fprintf(stderr, "Could not begin Metal frame: %s\n", rendererError.c_str());
                    std::exit(EXIT_FAILURE);
                }
                id<MTLRenderCommandEncoder> encoder =
                    (__bridge id<MTLRenderCommandEncoder>)renderer.commandEncoder();
                if (encoder == nil) {
                    SDL_Delay(1);
                    continue;
                }

                const float aspect = static_cast<float>(pixelWidth) /
                                     static_cast<float>(pixelHeight);
                const simd_float4x4 projection =
                    makePerspective(0.95f, aspect, 0.1f, 100.0f);
                const simd_float4x4 model = simd_mul(
                    makeTranslation(0.0f, 0.0f, -3.2f),
                    simd_mul(makeRotationY(rotation), makeRotationX(rotation * 0.63f)));
                const Uniforms uniforms{simd_mul(projection, model)};

                [encoder setRenderPipelineState:pipeline];
                [encoder setDepthStencilState:depthState];
                [encoder setCullMode:MTLCullModeNone];
                [encoder setVertexBuffer:vertexBuffer offset:0 atIndex:0];
                [encoder setVertexBytes:&uniforms length:sizeof(uniforms) atIndex:1];
                [encoder setFragmentTexture:grassTexture atIndex:0];
                [encoder setFragmentSamplerState:sampler atIndex:0];
                [encoder drawPrimitives:MTLPrimitiveTypeTriangle
                            vertexStart:0
                            vertexCount:static_cast<NSUInteger>(vertices.size())];
                renderer.endFrame();
            }
        }

        SDL_Metal_DestroyView(metalView);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
    return EXIT_SUCCESS;
}
