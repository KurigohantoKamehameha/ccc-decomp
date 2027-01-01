// Vulkan, Direct3D 12 and Metal through SDL's GPU functions.
#include "graphics_backend.h"
#include "graphics_sdl.h"
#include "movie.h"
#include "../../settings.h"

#include "../../shaders/game_shaders.h"
#include "../../shaders/game_shaders_msl.h"
#include "../../shaders/movie_shaders.h"
#include "../../shaders/movie_shaders_msl.h"
#include "../platform.h"

#include <stddef.h>
#include <string.h>

#define MAX_IMAGES 16384
#define COLOR_FORMAT SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM
#define DEPTH_FORMAT SDL_GPU_TEXTUREFORMAT_D16_UNORM
#define MOVIE_FORMAT SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT
// Linear, clamped across, clamped down, and with the smaller pictures for the distance
#define SAMPLER_COUNT 16
#define SAMPLER_DISTANCE 8
#define MOST_ANISOTROPY 8
#define MOST_LEVEL 16
#define COMPARE_COUNT 8
// Blend, compare, and four options that are on or off
#define PIPELINE_COUNT (GRAPHICS_BLEND_COUNT * COMPARE_COUNT * 16)
#define FIRST_BUFFER_SIZE 0x100000
#define MOST_WAITING (32u << 20)

typedef struct Image {
    SDL_GPUTexture *texture;
    GraphicsKind kind;
    int width, height;
    int levels;
} Image;

typedef struct Fill {
    int image;
    Uint32 offset;
} Fill;

static SDL_GPUDevice *s_Device;
static int s_HasAnisotropy;
static SDL_Window *s_Window;
static SDL_GPUShader *s_VertexShader;
static SDL_GPUShader *s_PixelShader;
static SDL_GPUSampler *s_Samplers[SAMPLER_COUNT];
static SDL_GPUGraphicsPipeline *s_Pipelines[PIPELINE_COUNT];
static Image s_Images[MAX_IMAGES];
static int s_LastImage;
static SDL_GPUBuffer *s_VertexBuffer;
static Uint32 s_VertexBufferSize;
static SDL_GPUTransferBuffer *s_Transfer;
static Uint32 s_TransferSize;
// Pixels that wait for the next picture
static Uint8 *s_Waiting;
static Uint32 s_WaitingSize;
static Uint32 s_WaitingUsed;
static Fill *s_Fills;
static int s_FillCount;
static int s_FillRoom;
// A movie that waits to be redrawn, and the images between the steps
static int s_MovieFrom, s_MovieTo;
static int s_MovieWidth, s_MovieHeight;
static SDL_GPUTexture *s_MovieImages[MOVIE_IMAGE_COUNT];
// The second one is for the finished picture.
static SDL_GPUGraphicsPipeline *s_MoviePipelines[2];
static int s_Shown;
static int s_ShownWidth, s_ShownHeight;
static int s_IsShownNew;

static void Check(int isFine, const char *what)
{
    if (!isFine)
        SDL_Log("%s: %s", what, SDL_GetError());
}

static int CountLevels(GraphicsKind kind, int size)
{
    int levels = 1;
    if (kind != GRAPHICS_IMAGE || !Settings_Get(SETTING_SMOOTHS_DISTANCE))
        return 1;
    while (size >>= 1)
        levels++;
    return levels;
}

static int NewImage(GraphicsKind kind, int width, int height)
{
    const int levels = CountLevels(kind, SDL_max(width, height));
    SDL_GPUTextureCreateInfo info = {0};
    Image *image;
    int i;
    for (i = 1; i < MAX_IMAGES; i++) {
        s_LastImage = s_LastImage % (MAX_IMAGES - 1) + 1;
        if (!s_Images[s_LastImage].texture)
            break;
    }
    if (i == MAX_IMAGES)
        return 0;
    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.format = kind == GRAPHICS_DEPTH ? DEPTH_FORMAT : COLOR_FORMAT;
    info.usage = kind == GRAPHICS_DEPTH ? SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET
        : kind == GRAPHICS_TARGET || levels > 1 ? SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER
                                        : SDL_GPU_TEXTUREUSAGE_SAMPLER;
    info.width = width;
    info.height = height;
    info.layer_count_or_depth = 1;
    info.num_levels = levels;
    image = &s_Images[s_LastImage];
    image->texture = SDL_CreateGPUTexture(s_Device, &info);
    image->kind = kind;
    image->width = width;
    image->height = height;
    image->levels = levels;
    Check(image->texture != 0, "new image");
    return image->texture ? s_LastImage : 0;
}

static void FreeImage(int image)
{
    SDL_ReleaseGPUTexture(s_Device, s_Images[image].texture);
    s_Images[image].texture = 0;
    if (s_Shown == image)
        s_Shown = 0;
}

static Uint32 GetNewSize(Uint32 size, Uint32 wanted)
{
    size = size ? size : FIRST_BUFFER_SIZE;
    while (size < wanted)
        size *= 2;
    return size;
}

static void Upload(SDL_GPUCommandBuffer *commands, const GraphicsVertex *vertices, int vertexCount);

// Many large pictures at once would need too much memory in one piece, so full portions go ahead.
static void SendWaiting(void)
{
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(s_Device);
    SDL_GPUFence *fence;
    if (!commands)
        Platform_Fatal(SDL_GetError());
    Upload(commands, 0, 0);
    fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    if (!fence)
        Platform_Fatal(SDL_GetError());
    SDL_WaitForGPUFences(s_Device, true, &fence, 1);
    SDL_ReleaseGPUFence(s_Device, fence);
}

static void FillImage(int image, const uint32_t *pixels)
{
    const Uint32 size = s_Images[image].width * s_Images[image].height * 4;
    if (s_WaitingUsed && s_WaitingUsed + size > MOST_WAITING)
        SendWaiting();
    if (s_WaitingUsed + size > s_WaitingSize) {
        s_WaitingSize = GetNewSize(s_WaitingSize, s_WaitingUsed + size);
        s_Waiting = SDL_realloc(s_Waiting, s_WaitingSize);
    }
    if (s_FillCount == s_FillRoom) {
        s_FillRoom = s_FillRoom * 2 + 64;
        s_Fills = SDL_realloc(s_Fills, s_FillRoom * sizeof(*s_Fills));
    }
    if (!s_Waiting || !s_Fills)
        Platform_Fatal("no memory for textures");
    memcpy(s_Waiting + s_WaitingUsed, pixels, size);
    s_Fills[s_FillCount].image = image;
    s_Fills[s_FillCount++].offset = s_WaitingUsed;
    s_WaitingUsed += size;
}

static SDL_GPUShader *MakeShader(SDL_GPUShaderStage stage, int isForMovie);

static int MakeMoviePipelines(void)
{
    SDL_GPUShader *const vertexShader = MakeShader(SDL_GPU_SHADERSTAGE_VERTEX, 1);
    SDL_GPUShader *const pixelShader = MakeShader(SDL_GPU_SHADERSTAGE_FRAGMENT, 1);
    int i;
    for (i = 0; i < 2 && vertexShader && pixelShader; i++) {
        const SDL_GPUColorTargetDescription color = {i ? COLOR_FORMAT : MOVIE_FORMAT, {0}};
        SDL_GPUGraphicsPipelineCreateInfo info = {0};
        info.vertex_shader = vertexShader;
        info.fragment_shader = pixelShader;
        info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
        info.target_info.color_target_descriptions = &color;
        info.target_info.num_color_targets = 1;
        s_MoviePipelines[i] = SDL_CreateGPUGraphicsPipeline(s_Device, &info);
    }
    SDL_ReleaseGPUShader(s_Device, vertexShader);
    SDL_ReleaseGPUShader(s_Device, pixelShader);
    return s_MoviePipelines[0] && s_MoviePipelines[1];
}

static int MakeMovieImages(int width, int height)
{
    SDL_GPUTextureCreateInfo info = {0};
    int i;
    if (s_MovieImages[MOVIE_FIRST] && s_MovieWidth == width && s_MovieHeight == height)
        return 1;
    info.format = MOVIE_FORMAT;
    info.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    info.width = width;
    info.height = height;
    info.layer_count_or_depth = 1;
    info.num_levels = 1;
    for (i = MOVIE_FIRST; i <= MOVIE_CLEAN; i++) {
        SDL_ReleaseGPUTexture(s_Device, s_MovieImages[i]);
        s_MovieImages[i] = SDL_CreateGPUTexture(s_Device, &info);
        if (!s_MovieImages[i])
            return 0;
    }
    s_MovieWidth = width;
    s_MovieHeight = height;
    return 1;
}

static void EnlargeImage(int from, int to, int width, int height)
{
    if ((!s_MoviePipelines[0] && !MakeMoviePipelines()) || !MakeMovieImages(width, height)) {
        Check(0, "movie");
        return;
    }
    s_MovieFrom = from;
    s_MovieTo = to;
}

static void RedrawMovie(SDL_GPUCommandBuffer *commands)
{
    int i;
    s_MovieImages[MOVIE_SOURCE] = s_Images[s_MovieFrom].texture;
    s_MovieImages[MOVIE_FINISHED] = s_Images[s_MovieTo].texture;
    for (i = 0; i < MOVIE_STEP_COUNT && s_MovieImages[MOVIE_SOURCE] && s_MovieImages[MOVIE_FINISHED]; i++) {
        const MovieStep *step = &g_MovieSteps[i];
        const SDL_GPUTextureSamplerBinding textures[2] = {
            {s_MovieImages[step->values], s_Samplers[0]}, {s_MovieImages[step->picture], s_Samplers[0]}};
        SDL_GPUColorTargetInfo target = {0};
        SDL_GPURenderPass *pass;
        MovieLayer layer;
        Movie_GetLayer(i, s_MovieWidth, s_MovieHeight, s_Images[s_MovieFrom].width, s_Images[s_MovieFrom].height, &layer);
        target.texture = s_MovieImages[step->target];
        target.load_op = SDL_GPU_LOADOP_DONT_CARE;
        target.store_op = SDL_GPU_STOREOP_STORE;
        target.cycle = true;
        pass = SDL_BeginGPURenderPass(commands, &target, 1, 0);
        SDL_BindGPUGraphicsPipeline(pass, s_MoviePipelines[step->target == MOVIE_FINISHED]);
        SDL_BindGPUFragmentSamplers(pass, 0, textures, 2);
        SDL_PushGPUFragmentUniformData(commands, 0, &layer, sizeof(layer));
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        SDL_EndGPURenderPass(pass);
    }
    s_MovieTo = 0;
}

static void MakeRoom(Uint32 vertexSize)
{
    const Uint32 transferSize = GetNewSize(s_TransferSize, s_WaitingUsed + vertexSize);
    const Uint32 bufferSize = GetNewSize(s_VertexBufferSize, vertexSize);
    if (transferSize != s_TransferSize) {
        SDL_GPUTransferBufferCreateInfo info = {SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, transferSize, 0};
        SDL_ReleaseGPUTransferBuffer(s_Device, s_Transfer);
        s_Transfer = SDL_CreateGPUTransferBuffer(s_Device, &info);
        s_TransferSize = transferSize;
    }
    if (bufferSize != s_VertexBufferSize) {
        SDL_GPUBufferCreateInfo info = {SDL_GPU_BUFFERUSAGE_VERTEX, bufferSize, 0};
        SDL_ReleaseGPUBuffer(s_Device, s_VertexBuffer);
        s_VertexBuffer = SDL_CreateGPUBuffer(s_Device, &info);
        s_VertexBufferSize = bufferSize;
    }
    if (!s_Transfer || !s_VertexBuffer)
        Platform_Fatal(SDL_GetError());
}

static void Upload(SDL_GPUCommandBuffer *commands, const GraphicsVertex *vertices, int vertexCount)
{
    const Uint32 vertexSize = vertexCount * sizeof(*vertices);
    SDL_GPUCopyPass *pass;
    Uint8 *to;
    int i;
    if (!vertexSize && !s_FillCount)
        return;
    MakeRoom(vertexSize);
    to = SDL_MapGPUTransferBuffer(s_Device, s_Transfer, true);
    if (!to)
        Platform_Fatal(SDL_GetError());
    memcpy(to, s_Waiting, s_WaitingUsed);
    memcpy(to + s_WaitingUsed, vertices, vertexSize);
    SDL_UnmapGPUTransferBuffer(s_Device, s_Transfer);
    pass = SDL_BeginGPUCopyPass(commands);
    for (i = 0; i < s_FillCount; i++) {
        const Image *image = &s_Images[s_Fills[i].image];
        SDL_GPUTextureTransferInfo from = {s_Transfer, s_Fills[i].offset, 0, 0};
        SDL_GPUTextureRegion region = {0};
        // It may have been freed again since.
        if (!image->texture)
            continue;
        region.texture = image->texture;
        region.w = image->width;
        region.h = image->height;
        region.d = 1;
        SDL_UploadToGPUTexture(pass, &from, &region, true);
    }
    if (vertexSize) {
        SDL_GPUTransferBufferLocation from = {s_Transfer, s_WaitingUsed};
        SDL_GPUBufferRegion region = {s_VertexBuffer, 0, vertexSize};
        SDL_UploadToGPUBuffer(pass, &from, &region, true);
    }
    SDL_EndGPUCopyPass(pass);
    for (i = 0; i < s_FillCount; i++) {
        const Image *image = &s_Images[s_Fills[i].image];
        if (image->texture && image->levels > 1)
            SDL_GenerateMipmapsForGPUTexture(commands, image->texture);
    }
    s_FillCount = 0;
    s_WaitingUsed = 0;
    if (s_MovieTo)
        RedrawMovie(commands);
}

static SDL_GPUGraphicsPipeline *MakePipeline(const GraphicsDraw *draw, int hasDepth)
{
    static const SDL_GPUCompareOp compares[COMPARE_COUNT] = {SDL_GPU_COMPAREOP_NEVER, SDL_GPU_COMPAREOP_ALWAYS, SDL_GPU_COMPAREOP_EQUAL,
        SDL_GPU_COMPAREOP_NOT_EQUAL, SDL_GPU_COMPAREOP_LESS, SDL_GPU_COMPAREOP_LESS_OR_EQUAL, SDL_GPU_COMPAREOP_GREATER,
        SDL_GPU_COMPAREOP_GREATER_OR_EQUAL};
    static const struct {
        SDL_GPUBlendFactor source, target;
        SDL_GPUBlendOp operation;
    } factors[GRAPHICS_BLEND_COUNT] = {
        {SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDFACTOR_ZERO, SDL_GPU_BLENDOP_ADD},
        {SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_GPU_BLENDOP_ADD},
        {SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDOP_ADD},
        {SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDOP_REVERSE_SUBTRACT},
        {SDL_GPU_BLENDFACTOR_DST_COLOR, SDL_GPU_BLENDFACTOR_ZERO, SDL_GPU_BLENDOP_ADD},
        {SDL_GPU_BLENDFACTOR_SRC_ALPHA, SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_COLOR, SDL_GPU_BLENDOP_ADD},
        {SDL_GPU_BLENDFACTOR_SRC_ALPHA, SDL_GPU_BLENDFACTOR_SRC_COLOR, SDL_GPU_BLENDOP_SUBTRACT},
    };
    static const SDL_GPUVertexAttribute attributes[] = {
        {0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(GraphicsVertex, x)},
        {1, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(GraphicsVertex, u)},
        {2, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT, offsetof(GraphicsVertex, fog)},
        {3, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, offsetof(GraphicsVertex, color)},
        {4, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, offsetof(GraphicsVertex, specular)},
    };
    const SDL_GPUVertexBufferDescription buffer = {0, sizeof(GraphicsVertex), SDL_GPU_VERTEXINPUTRATE_VERTEX, 0};
    SDL_GPUColorTargetDescription color = {COLOR_FORMAT, {0}};
    SDL_GPUColorTargetBlendState *blend = &color.blend_state;
    SDL_GPUGraphicsPipelineCreateInfo info = {0};
    SDL_GPUGraphicsPipeline *pipeline;
    blend->enable_blend = draw->blend != GRAPHICS_BLEND_OFF;
    blend->src_color_blendfactor = factors[draw->blend].source;
    blend->dst_color_blendfactor = factors[draw->blend].target;
    blend->color_blend_op = factors[draw->blend].operation;
    blend->src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
    blend->dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
    blend->alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    blend->enable_color_write_mask = true;
    if (draw->writesColor)
        blend->color_write_mask |= SDL_GPU_COLORCOMPONENT_R | SDL_GPU_COLORCOMPONENT_G | SDL_GPU_COLORCOMPONENT_B;
    if (draw->writesAlpha)
        blend->color_write_mask |= SDL_GPU_COLORCOMPONENT_A;
    info.vertex_shader = s_VertexShader;
    info.fragment_shader = s_PixelShader;
    info.vertex_input_state.vertex_buffer_descriptions = &buffer;
    info.vertex_input_state.num_vertex_buffers = 1;
    info.vertex_input_state.vertex_attributes = attributes;
    info.vertex_input_state.num_vertex_attributes = SDL_arraysize(attributes);
    info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    info.rasterizer_state.enable_depth_clip = true;
    info.target_info.color_target_descriptions = &color;
    info.target_info.num_color_targets = 1;
    if (hasDepth) {
        info.target_info.has_depth_stencil_target = true;
        info.target_info.depth_stencil_format = DEPTH_FORMAT;
        info.depth_stencil_state.enable_depth_test = draw->depthTest != GRAPHICS_ALWAYS || draw->writesDepth;
        info.depth_stencil_state.enable_depth_write = draw->writesDepth;
        info.depth_stencil_state.compare_op = compares[draw->depthTest];
    }
    pipeline = SDL_CreateGPUGraphicsPipeline(s_Device, &info);
    if (!pipeline)
        Platform_Fatal(SDL_GetError());
    return pipeline;
}

static SDL_GPUGraphicsPipeline *GetPipeline(const GraphicsDraw *draw, int hasDepth)
{
    const int options = (draw->writesDepth != 0) | (draw->writesColor != 0) << 1 | (draw->writesAlpha != 0) << 2 | (hasDepth != 0) << 3;
    SDL_GPUGraphicsPipeline **pipeline = &s_Pipelines[(draw->blend * COMPARE_COUNT + draw->depthTest) * 16 + options];
    if (!*pipeline)
        *pipeline = MakePipeline(draw, hasDepth);
    return *pipeline;
}

// Everything that stays the same between draw commands
typedef struct Pass {
    SDL_GPURenderPass *pass;
    int color, depth;
    int width, height;
    float scale;
    SDL_GPUGraphicsPipeline *pipeline;
} Pass;

static void BeginPass(SDL_GPUCommandBuffer *commands, Pass *pass, int isNew)
{
    const float place[4] = {2.0f / pass->width, 2.0f / pass->height, 0, 0};
    const SDL_GPUBufferBinding vertices = {s_VertexBuffer, 0};
    SDL_GPUColorTargetInfo color = {0};
    SDL_GPUDepthStencilTargetInfo depth = {0};
    color.texture = s_Images[pass->color].texture;
    color.load_op = isNew ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
    color.store_op = SDL_GPU_STOREOP_STORE;
    if (pass->depth) {
        depth.texture = s_Images[pass->depth].texture;
        depth.load_op = isNew ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
        depth.store_op = SDL_GPU_STOREOP_STORE;
        depth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
        depth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
    }
    pass->pass = SDL_BeginGPURenderPass(commands, &color, 1, pass->depth ? &depth : 0);
    pass->pipeline = 0;
    if (s_VertexBuffer)
        SDL_BindGPUVertexBuffers(pass->pass, 0, &vertices, 1);
    SDL_PushGPUVertexUniformData(commands, 0, place, sizeof(place));
}

static void EndPass(Pass *pass)
{
    if (pass->pass)
        SDL_EndGPURenderPass(pass->pass);
    pass->pass = 0;
}

static void Draw(SDL_GPUCommandBuffer *commands, Pass *pass, const GraphicsDraw *draw)
{
    const float scale = pass->scale;
    SDL_GPUGraphicsPipeline *pipeline = GetPipeline(draw, pass->depth);
    SDL_GPUViewport viewport = {0, 0, pass->width * scale, pass->height * scale, draw->minDepth, draw->maxDepth};
    SDL_GPUTextureSamplerBinding binding;
    SDL_Rect cut;
    const int right = SDL_min(draw->right, pass->width);
    const int bottom = SDL_min(draw->bottom, pass->height);
    if (right <= draw->left || bottom <= draw->top)
        return;
    if (pipeline != pass->pipeline)
        SDL_BindGPUGraphicsPipeline(pass->pass, pipeline);
    pass->pipeline = pipeline;
    cut.x = (int)(draw->left * scale);
    cut.y = (int)(draw->top * scale);
    cut.w = (int)(right * scale) - cut.x;
    cut.h = (int)(bottom * scale) - cut.y;
    SDL_SetGPUViewport(pass->pass, &viewport);
    SDL_SetGPUScissor(pass->pass, &cut);
    binding.texture = s_Images[draw->texture].texture;
    binding.sampler = s_Samplers[(draw->isLinear != 0) | (draw->clampsU != 0) << 1 | (draw->clampsV != 0) << 2 |
        (draw->isLinear && s_Images[draw->texture].levels > 1 ? SAMPLER_DISTANCE : 0)];
    SDL_BindGPUFragmentSamplers(pass->pass, 0, &binding, 1);
    SDL_PushGPUFragmentUniformData(commands, 0, &draw->shade, sizeof(draw->shade));
    SDL_DrawGPUPrimitives(pass->pass, draw->vertexCount, 1, draw->firstVertex, 0);
}

static void Copy(SDL_GPUCommandBuffer *commands, int from, int to)
{
    const SDL_GPUTextureLocation source = {s_Images[from].texture, 0, 0, 0, 0, 0};
    const SDL_GPUTextureLocation target = {s_Images[to].texture, 0, 0, 0, 0, 0};
    SDL_GPUCopyPass *pass = SDL_BeginGPUCopyPass(commands);
    SDL_CopyGPUTextureToTexture(pass, &source, &target, s_Images[from].width, s_Images[from].height, 1, false);
    SDL_EndGPUCopyPass(pass);
}

// The pictures the graphics card has not finished yet, the oldest first. Without a limit a slow card would fall behind more and more, and
// everything the player does would show later and later.
#define MOST_PLAYED 3
// Waiting for two pictures is late. One late picture in three is enough to get here within a few seconds, and a short hitch is not.
#define LATE_STEP 2
#define MOST_LATE 60

static SDL_GPUFence *s_Played[MOST_PLAYED];
static SDL_GPUFence *s_LastPlayed;
static int s_PlayedCount;

static void ForgetOldest(void)
{
    SDL_ReleaseGPUFence(s_Device, s_Played[0]);
    s_PlayedCount--;
    memmove(s_Played, s_Played + 1, s_PlayedCount * sizeof(s_Played[0]));
}

static void WatchSpeed(void)
{
    static int late;
    while (s_PlayedCount && SDL_QueryGPUFence(s_Device, s_Played[0]))
        ForgetOldest();
    late = SDL_max(late + (s_PlayedCount >= 2 ? LATE_STEP : -1), 0);
    if (late >= MOST_LATE) {
        late = 0;
        GraphicsSdl_TellSlow();
    }
    if (s_PlayedCount == MOST_PLAYED) {
        SDL_WaitForGPUFences(s_Device, true, s_Played, 1);
        ForgetOldest();
    }
    if (s_LastPlayed)
        s_Played[s_PlayedCount++] = s_LastPlayed;
    s_LastPlayed = 0;
}

static void Play(const GraphicsVertex *vertices, int vertexCount, const GraphicsCommand *list, int count)
{
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(s_Device);
    Pass pass = {0};
    int i;
    if (!commands) {
        Check(0, "picture");
        return;
    }
    Upload(commands, vertices, vertexCount);
    for (i = 0; i < count; i++) {
        const GraphicsCommand *command = &list[i];
        switch (command->kind) {
        case GRAPHICS_SET_TARGET:
            EndPass(&pass);
            pass.color = command->as.target.color;
            pass.depth = command->as.target.depth;
            pass.width = command->as.target.width;
            pass.height = command->as.target.height;
            pass.scale = (float)s_Images[pass.color].width / pass.width;
            BeginPass(commands, &pass, command->as.target.isNew);
            break;
        case GRAPHICS_COPY:
            EndPass(&pass);
            Copy(commands, command->as.copy.from, command->as.copy.to);
            break;
        default:
            if (command->as.draw.vertexCount)
                Draw(commands, &pass, &command->as.draw);
            break;
        }
    }
    EndPass(&pass);
    SDL_ReleaseGPUFence(s_Device, s_LastPlayed);
    s_LastPlayed = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    Check(s_LastPlayed != 0, "picture");
}

static uint32_t *ReadShown(int *width, int *height)
{
    const Uint32 size = s_ShownWidth * s_ShownHeight * 4;
    const SDL_GPUTransferBufferCreateInfo info = {SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, size, 0};
    SDL_GPUTextureRegion region = {0};
    SDL_GPUTextureTransferInfo to = {0};
    SDL_GPUCommandBuffer *commands;
    SDL_GPUCopyPass *pass;
    SDL_GPUFence *fence;
    uint32_t *pixels = 0;
    const void *from;
    if (!s_Shown)
        return 0;
    to.transfer_buffer = SDL_CreateGPUTransferBuffer(s_Device, &info);
    commands = SDL_AcquireGPUCommandBuffer(s_Device);
    region.texture = s_Images[s_Shown].texture;
    region.w = s_ShownWidth;
    region.h = s_ShownHeight;
    region.d = 1;
    pass = SDL_BeginGPUCopyPass(commands);
    SDL_DownloadFromGPUTexture(pass, &region, &to);
    SDL_EndGPUCopyPass(pass);
    fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    SDL_WaitForGPUFences(s_Device, true, &fence, 1);
    SDL_ReleaseGPUFence(s_Device, fence);
    from = SDL_MapGPUTransferBuffer(s_Device, to.transfer_buffer, false);
    if (from) {
        pixels = SDL_malloc(size);
        if (pixels)
            memcpy(pixels, from, size);
        SDL_UnmapGPUTransferBuffer(s_Device, to.transfer_buffer);
    }
    SDL_ReleaseGPUTransferBuffer(s_Device, to.transfer_buffer);
    *width = s_ShownWidth;
    *height = s_ShownHeight;
    return pixels;
}

static void Show(int image, int width, int height)
{
    s_Shown = image;
    s_ShownWidth = width;
    s_ShownHeight = height;
    s_IsShownNew = 1;
    WatchSpeed();
    if (!s_Window) {
        static const uint32_t nothing[1];
        uint32_t *pixels = Platform_WantsPicture() ? ReadShown(&width, &height) : 0;
        Platform_Present(pixels ? pixels : nothing, pixels ? width : 1, pixels ? height : 1);
        SDL_free(pixels);
    }
}

// Without waiting for the monitor, the newest picture replaces one that is not shown yet.
static void UpdateSync(void)
{
    static int isSynced = 1;
    SDL_GPUPresentMode mode = SDL_GPU_PRESENTMODE_VSYNC;
    if (isSynced == Settings_Get(SETTING_VSYNC))
        return;
    isSynced = Settings_Get(SETTING_VSYNC);
    if (!isSynced && SDL_WindowSupportsGPUPresentMode(s_Device, s_Window, SDL_GPU_PRESENTMODE_MAILBOX))
        mode = SDL_GPU_PRESENTMODE_MAILBOX;
    else if (!isSynced && SDL_WindowSupportsGPUPresentMode(s_Device, s_Window, SDL_GPU_PRESENTMODE_IMMEDIATE))
        mode = SDL_GPU_PRESENTMODE_IMMEDIATE;
    SDL_SetGPUSwapchainParameters(s_Device, s_Window, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, mode);
}

static void Update(int isWindowOld)
{
    SDL_GPUCommandBuffer *commands;
    SDL_GPUTexture *window;
    SDL_GPUBlitInfo blit = {0};
    Uint32 width, height;
    float scale;
    if (!s_Shown || (!s_IsShownNew && !isWindowOld))
        return;
    UpdateSync();
    commands = SDL_AcquireGPUCommandBuffer(s_Device);
    if (!commands)
        return;
    // There is none while the window is hidden or the last pictures are not on the screen yet. Then the next call tries again.
    if (!SDL_AcquireGPUSwapchainTexture(commands, s_Window, &window, &width, &height) || !window) {
        SDL_SubmitGPUCommandBuffer(commands);
        return;
    }
    scale = GraphicsSdl_FitPicture(width, height, s_ShownWidth, s_ShownHeight);
    blit.source.texture = s_Images[s_Shown].texture;
    blit.source.w = s_ShownWidth;
    blit.source.h = s_ShownHeight;
    blit.destination.texture = window;
    blit.destination.w = (Uint32)(s_ShownWidth * scale + 0.5f);
    blit.destination.h = (Uint32)(s_ShownHeight * scale + 0.5f);
    blit.destination.x = (width - blit.destination.w) / 2;
    blit.destination.y = (height - blit.destination.h) / 2;
    blit.load_op = SDL_GPU_LOADOP_CLEAR;
    blit.clear_color.a = 1;
    blit.filter = SDL_GPU_FILTER_LINEAR;
    SDL_BlitGPUTexture(commands, &blit);
    SDL_SubmitGPUCommandBuffer(commands);
    s_IsShownNew = 0;
}

static SDL_GPUShader *MakeShader(SDL_GPUShaderStage stage, int isForMovie)
{
#define SET_CODE(name) \
    do { \
        info.code = (const Uint8 *)name; \
        info.code_size = sizeof(name); \
    } while (0)
    const int isVertex = stage == SDL_GPU_SHADERSTAGE_VERTEX;
    SDL_GPUShaderCreateInfo info = {0};
    if (SDL_GetGPUShaderFormats(s_Device) & SDL_GPU_SHADERFORMAT_SPIRV) {
        info.format = SDL_GPU_SHADERFORMAT_SPIRV;
        if (isForMovie && isVertex)
            SET_CODE(s_MovieVertexSpirv);
        else if (isForMovie)
            SET_CODE(s_MoviePixelSpirv);
        else if (isVertex)
            SET_CODE(s_VertexSpirv);
        else
            SET_CODE(s_PixelSpirv);
    } else if (SDL_GetGPUShaderFormats(s_Device) & SDL_GPU_SHADERFORMAT_MSL) {
        info.format = SDL_GPU_SHADERFORMAT_MSL;
        if (isForMovie && isVertex)
            SET_CODE(s_MovieVertexMsl);
        else if (isForMovie)
            SET_CODE(s_MoviePixelMsl);
        else if (isVertex)
            SET_CODE(s_VertexMsl);
        else
            SET_CODE(s_PixelMsl);
    } else {
        info.format = SDL_GPU_SHADERFORMAT_DXIL;
        if (isForMovie && isVertex)
            SET_CODE(s_MovieVertexDxil);
        else if (isForMovie)
            SET_CODE(s_MoviePixelDxil);
        else if (isVertex)
            SET_CODE(s_VertexDxil);
        else
            SET_CODE(s_PixelDxil);
    }
    info.entrypoint = isVertex ? "MainVertex" : "MainPixel";
    info.stage = stage;
    info.num_samplers = isVertex ? 0 : isForMovie ? 2 : 1;
    info.num_uniform_buffers = !isVertex || !isForMovie;
    return SDL_CreateGPUShader(s_Device, &info);
}

static int MakeSamplers(void)
{
    int i;
    for (i = 0; i < SAMPLER_COUNT; i++) {
        SDL_GPUSamplerCreateInfo info = {0};
        info.min_filter = info.mag_filter = i & 1 ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
        info.address_mode_u = i & 2 ? SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE : SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
        info.address_mode_v = i & 4 ? SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE : SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
        // Direct3D 12 loses the device when such a sampler does not read smoothly.
        if (i & SAMPLER_DISTANCE && i & 1) {
            info.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_LINEAR;
            info.max_lod = MOST_LEVEL;
            info.enable_anisotropy = s_HasAnisotropy;
            info.max_anisotropy = MOST_ANISOTROPY;
        }
        s_Samplers[i] = SDL_CreateGPUSampler(s_Device, &info);
        if (!s_Samplers[i])
            return 0;
    }
    return 1;
}

// Asks for nothing the port does not use, so that older chips are accepted too. A software version of Vulkan would only be a
// slower way to do what the port's own software renderer does.
static SDL_GPUDevice *OpenDevice(const char *driver, int savesPower, int hasAnisotropy)
{
    static const char *const unused[] = {SDL_PROP_GPU_DEVICE_CREATE_FEATURE_CLIP_DISTANCE_BOOLEAN,
        SDL_PROP_GPU_DEVICE_CREATE_FEATURE_DEPTH_CLAMPING_BOOLEAN,
        SDL_PROP_GPU_DEVICE_CREATE_FEATURE_INDIRECT_DRAW_FIRST_INSTANCE_BOOLEAN};
    const SDL_PropertiesID wishes = SDL_CreateProperties();
    SDL_GPUDevice *device;
    unsigned int i;
    for (i = 0; i < SDL_arraysize(unused); i++)
        SDL_SetBooleanProperty(wishes, unused[i], false);
    SDL_SetBooleanProperty(wishes, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_ANISOTROPY_BOOLEAN, hasAnisotropy);
    SDL_SetBooleanProperty(wishes, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, false);
    SDL_SetBooleanProperty(wishes, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN, true);
    SDL_SetBooleanProperty(wishes, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_DXIL_BOOLEAN, true);
    SDL_SetBooleanProperty(wishes, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_MSL_BOOLEAN, true);
    SDL_SetBooleanProperty(wishes, SDL_PROP_GPU_DEVICE_CREATE_D3D12_ALLOW_FEWER_RESOURCE_SLOTS_BOOLEAN, true);
    SDL_SetBooleanProperty(wishes, SDL_PROP_GPU_DEVICE_CREATE_VULKAN_REQUIRE_HARDWARE_ACCELERATION_BOOLEAN, true);
    SDL_SetBooleanProperty(wishes, SDL_PROP_GPU_DEVICE_CREATE_PREFERLOWPOWER_BOOLEAN, savesPower);
    if (driver)
        SDL_SetStringProperty(wishes, SDL_PROP_GPU_DEVICE_CREATE_NAME_STRING, driver);
    device = SDL_CreateGPUDeviceWithProperties(wishes);
    SDL_DestroyProperties(wishes);
    return device;
}

static void Close(void);

static const GraphicsDevice *Open(SDL_Window **windowToUse, const char *driver, int savesPower, int *mostScale)
{
    static GraphicsDevice device = {0, NewImage, FreeImage, FillImage, Play, Show, GraphicsSdl_GetScale, 0};
    SDL_Window *window = windowToUse ? *windowToUse : 0;
    (void)mostScale;
    s_HasAnisotropy = 1;
    s_Device = OpenDevice(driver, savesPower, 1);
    if (!s_Device) {
        s_HasAnisotropy = 0;
        s_Device = OpenDevice(driver, savesPower, 0);
    }
    if (s_Device && (!window || SDL_ClaimWindowForGPUDevice(s_Device, window))) {
        s_Window = window;
        s_VertexShader = MakeShader(SDL_GPU_SHADERSTAGE_VERTEX, 0);
        s_PixelShader = MakeShader(SDL_GPU_SHADERSTAGE_FRAGMENT, 0);
        if (s_VertexShader && s_PixelShader && MakeSamplers()) {
            device.name = SDL_GetGPUDeviceDriver(s_Device);
            if (SDL_GPUTextureSupportsFormat(s_Device, MOVIE_FORMAT, SDL_GPU_TEXTURETYPE_2D,
                    SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER))
                device.enlarge = EnlargeImage;
            SDL_Log("graphics card: %s, %s", device.name,
                SDL_GetStringProperty(SDL_GetGPUDeviceProperties(s_Device), SDL_PROP_GPU_DEVICE_NAME_STRING, "no name"));
            return &device;
        }
    }
    SDL_Log("%s: %s", driver ? driver : "graphics card", SDL_GetError());
    Close();
    return 0;
}

static void Close(void)
{
    int i;
    if (!s_Device)
        return;
    SDL_WaitForGPUIdle(s_Device);
    while (s_PlayedCount)
        ForgetOldest();
    SDL_ReleaseGPUFence(s_Device, s_LastPlayed);
    s_LastPlayed = 0;
    for (i = 1; i < MAX_IMAGES; i++)
        SDL_ReleaseGPUTexture(s_Device, s_Images[i].texture);
    for (i = 0; i < PIPELINE_COUNT; i++)
        SDL_ReleaseGPUGraphicsPipeline(s_Device, s_Pipelines[i]);
    for (i = MOVIE_FIRST; i <= MOVIE_CLEAN; i++)
        SDL_ReleaseGPUTexture(s_Device, s_MovieImages[i]);
    for (i = 0; i < 2; i++)
        SDL_ReleaseGPUGraphicsPipeline(s_Device, s_MoviePipelines[i]);
    for (i = 0; i < SAMPLER_COUNT; i++)
        SDL_ReleaseGPUSampler(s_Device, s_Samplers[i]);
    SDL_ReleaseGPUShader(s_Device, s_VertexShader);
    SDL_ReleaseGPUShader(s_Device, s_PixelShader);
    SDL_ReleaseGPUBuffer(s_Device, s_VertexBuffer);
    SDL_ReleaseGPUTransferBuffer(s_Device, s_Transfer);
    if (s_Window)
        SDL_ReleaseWindowFromGPUDevice(s_Device, s_Window);
    SDL_DestroyGPUDevice(s_Device);
    s_Device = 0;
    s_Window = 0;
}

const GraphicsBackend g_GpuBackend = {Open, Close, Update, ReadShown};
