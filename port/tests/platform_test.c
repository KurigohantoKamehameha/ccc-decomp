// A program for machines that may not have the game's data, such as those of GitHub: tries the memory and the threads the game needs, and draws
// a picture with every kind of blending, test and texture. Usage: platform_test --renderer NAME --picture FILE.ppm
// With --hidden as the first argument it draws without the window.
#include "../platform/platform.h"
#include "../platform/sdl/graphics_sdl.h"
#include "../psp/address.h"
#include "../psp/kernel.h"
#include "../settings.h"

#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 480
#define HEIGHT 272
// Without a window the picture goes through a place of this size.
#define SCALE 1
#define TEXTURE_SIZE 64
#define CELL 32
#define MOST_DRAWS 400
#define MOVIE_WIDTH 64
#define MOVIE_HEIGHT 48

static GraphicsVertex s_Vertices[MOST_DRAWS * 6];
static GraphicsCommand s_Commands[MOST_DRAWS];
static int s_VertexCount, s_CommandCount;
static uint32_t s_Pixels[TEXTURE_SIZE * TEXTURE_SIZE];
static uint32_t s_Screen[WIDTH * HEIGHT * SCALE * SCALE];

static void Need(int isRight, const char *what)
{
    if (isRight)
        return;
    Platform_Log(what);
    exit(1);
}

static void CheckStack(void *signal)
{
    int onStack = 0;
    const uint32_t address = Address_Of(&onStack);
    Need(Address_IsPlace(address) && Address_Get(address) == &onStack, "a stack is not where the game can keep its address");
    Platform_RaiseSignal(signal);
}

static void CheckMemory(void)
{
    static int inProgram;
    PlatformSignal *signal = Platform_NewSignal();
    char *video = Address_Get(Kernel_GetVideoMemory());
    char *first, *second;
    int i;
    video[0] = 1;
    Need(Address_Get(Address_Of(&inProgram)) == &inProgram, "a variable is not where the game can keep its address");
    first = Platform_NewLowMemory(300000);
    second = Platform_NewLowMemory(1);
    Need(first && second && first != second, "no low memory");
    Need(Address_Get(Address_Of(first)) == first && Address_Get(Address_Of(second)) == second, "low memory is not low");
    memset(first, 1, 300000);
    Platform_DeleteLowMemory(first, 300000);
    first = Platform_NewLowMemory(300000);
    for (i = 0; i < 300000; i++)
        Need(!first[i], "low memory is not empty");
    for (i = 0; i < 100; i++) {
        Need(Platform_StartThread(CheckStack, signal, 0x40000), "no thread");
        Platform_WaitSignal(signal);
    }
    Platform_Log("memory and threads: right");
}

static void SetTarget(int color, int depth, int width, int height)
{
    GraphicsCommand *command = &s_Commands[s_CommandCount++];
    command->kind = GRAPHICS_SET_TARGET;
    command->as.target.color = color;
    command->as.target.depth = depth;
    command->as.target.width = width;
    command->as.target.height = height;
    command->as.target.isNew = 1;
}

// A square that leans over the picture's depth, with another colour at each corner.
static GraphicsDraw *AddSquare(float x, float y, float size, int texture, int hasTexture, float z, int alpha)
{
    static const int corners[6][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 0}, {1, 1}, {0, 1}};
    GraphicsCommand *command = &s_Commands[s_CommandCount++];
    GraphicsDraw *draw = &command->as.draw;
    int i;
    command->kind = GRAPHICS_DRAW;
    memset(draw, 0, sizeof(*draw));
    draw->firstVertex = s_VertexCount;
    draw->vertexCount = 6;
    draw->texture = texture;
    draw->depthTest = GRAPHICS_ALWAYS;
    draw->writesColor = draw->writesAlpha = 1;
    draw->right = WIDTH;
    draw->bottom = HEIGHT;
    draw->maxDepth = 1;
    draw->shade.texelU = draw->shade.texelV = 1.0f / TEXTURE_SIZE;
    draw->shade.hasTexture = (float)hasTexture;
    draw->shade.alphaTest = GRAPHICS_ALWAYS;
    draw->shade.alphaMask = 255;
    for (i = 0; i < 6; i++) {
        GraphicsVertex *vertex = &s_Vertices[s_VertexCount++];
        const int right = corners[i][0], down = corners[i][1];
        const GraphicsVertex made = {x + right * size, y + down * size, z + right * 0.2f, right * 1.5f * TEXTURE_SIZE, down * 1.5f * TEXTURE_SIZE, 1,
            (float)down, {(uint8_t)(right * 255), (uint8_t)(down * 255), 128, (uint8_t)alpha}, {(uint8_t)(down * 60), 0, (uint8_t)(right * 60), 0}};
        *vertex = made;
    }
    return draw;
}

static void DrawEverything(int texture)
{
    GraphicsDraw *draw;
    int i;
    draw = AddSquare(0, 0, WIDTH, texture, 1, 0.5f, 255);
    draw->shade.function = 3;
    draw->isLinear = 1;
    draw->writesDepth = 1;
    for (i = 0; i < GRAPHICS_BLEND_COUNT * 4; i++) {
        draw = AddSquare((float)(i % 14 * CELL + 4), (float)(i / 14 * CELL + 4), CELL - 4, texture, i & 1, 0.2f, 160);
        draw->blend = (GraphicsBlend)(i / 4);
        draw->shade.blend = (float)draw->blend;
        draw->shade.isStored = (i & 2) != 0;
    }
    for (i = 0; i < 5 * 4; i++) {
        draw = AddSquare((float)(i % 14 * CELL + 4), (float)(i / 14 * CELL + 2 * CELL + 4), CELL - 4, texture, 1, 0.2f, 200);
        draw->shade.function = (float)(i / 4);
        draw->shade.usesAlpha = i & 1;
        draw->shade.isDoubled = (i & 2) != 0;
        draw->shade.environment[0] = draw->shade.environment[1] = 200;
        draw->isLinear = i & 1;
        draw->clampsU = (i & 2) != 0;
        draw->clampsV = i & 1;
    }
    for (i = 0; i < 8 * 2; i++) {
        draw = AddSquare((float)(i % 14 * CELL + 4), (float)(i / 14 * CELL + 4 * CELL + 4), CELL - 4, texture, 1, 0.5f, 255);
        draw->depthTest = i < 8 ? (GraphicsCompare)i : GRAPHICS_ALWAYS;
        draw->shade.alphaTest = i < 8 ? GRAPHICS_ALWAYS : i - 8;
        draw->shade.alphaValue = 128;
        draw->shade.usesAlpha = 1;
        draw->shade.hasFog = i & 1;
        draw->shade.fogColor[0] = 255;
    }
    draw = AddSquare(4, 6 * CELL + 4, 2 * CELL, texture, 1, 0, 255);
    draw->left = 10;
    draw->top = 6 * CELL + 20;
    draw->right = 50;
    draw->bottom = 7 * CELL;
    draw = AddSquare(3 * CELL, 6 * CELL + 4, 2 * CELL, texture, 1, 0, 255);
    draw->writesColor = 0;
}

static void FillTexture(const GraphicsDevice *graphics, int image, int width, int height)
{
    int i;
    for (i = 0; i < width * height; i++) {
        const int x = i % width, y = i / width;
        const int isRound = (x - width / 2) * (x - width / 2) + (y - height / 2) * (y - height / 2) < width * height / 8;
        s_Pixels[i] = (uint32_t)(x * 4 | (isRound ? 255 : y * 3) << 8 | ((x ^ y) & 8 ? 200 : 30) << 16) | (uint32_t)(isRound ? 255 : x * 4) << 24;
    }
    graphics->fill(image, s_Pixels);
}

static int s_IsDone;

// The game draws on a thread of its own, and the first thread shows it. There they take turns, and the renderers rely on that.
static SDL_Mutex *s_Turn;

static void DrawOnThread(void *argument)
{
    const GraphicsDevice *graphics = argument;
    int color, depth, copy, texture, small, large;
    GraphicsDraw *draw;
    int i;
    SDL_LockMutex(s_Turn);
    color = graphics->newImage(GRAPHICS_TARGET, WIDTH * SCALE, HEIGHT * SCALE);
    depth = graphics->newImage(GRAPHICS_DEPTH, WIDTH * SCALE, HEIGHT * SCALE);
    copy = graphics->newImage(GRAPHICS_TARGET, WIDTH * SCALE, HEIGHT * SCALE);
    texture = graphics->newImage(GRAPHICS_IMAGE, TEXTURE_SIZE, TEXTURE_SIZE);
    small = graphics->newImage(GRAPHICS_IMAGE, MOVIE_WIDTH, MOVIE_HEIGHT);
    large = graphics->newImage(GRAPHICS_TARGET, MOVIE_WIDTH * 2, MOVIE_HEIGHT * 2);
    SDL_UnlockMutex(s_Turn);
    Need(color && depth && copy && texture && small && large, "no images");
    for (i = 0; i < 30; i++) {
        SDL_LockMutex(s_Turn);
        s_VertexCount = s_CommandCount = 0;
        FillTexture(graphics, texture, TEXTURE_SIZE, TEXTURE_SIZE);
        if (graphics->enlarge) {
            FillTexture(graphics, small, MOVIE_WIDTH, MOVIE_HEIGHT);
            graphics->enlarge(small, large, MOVIE_WIDTH, MOVIE_HEIGHT);
        }
        SetTarget(color, depth, WIDTH, HEIGHT);
        DrawEverything(texture);
        if (graphics->enlarge) {
            draw = AddSquare(6 * CELL, 6 * CELL + 4, 2 * CELL, large, 1, 0, 255);
            draw->shade.function = 3;
            draw->clampsU = draw->clampsV = 1;
            draw->shade.texelU = 1.0f / (MOVIE_WIDTH * 2);
            draw->shade.texelV = 1.0f / (MOVIE_HEIGHT * 2);
        }
        s_Commands[s_CommandCount].kind = GRAPHICS_COPY;
        s_Commands[s_CommandCount].as.copy.from = color;
        s_Commands[s_CommandCount++].as.copy.to = copy;
        Need(s_CommandCount < MOST_DRAWS, "too much to draw");
        graphics->play(s_Vertices, s_VertexCount, s_Commands, s_CommandCount);
        graphics->show(copy, WIDTH * SCALE, HEIGHT * SCALE);
        SDL_UnlockMutex(s_Turn);
        Platform_Sleep(20000);
    }
    __atomic_store_n(&s_IsDone, 1, __ATOMIC_RELEASE);
}

static void SavePicture(const char *path)
{
    int width = 0, height = 0, i;
    uint32_t *pixels = GraphicsSdl_ReadShown(&width, &height);
    FILE *file = fopen(path, "wb");
    Need(pixels && file && width == WIDTH * SCALE && height == HEIGHT * SCALE, "no picture");
    memcpy(s_Screen, pixels, sizeof(s_Screen));
    fprintf(file, "P6\n%d %d\n255\n", width, height);
    for (i = 0; i < width * height; i++) {
        const uint8_t color[3] = {(uint8_t)s_Screen[i], (uint8_t)(s_Screen[i] >> 8), (uint8_t)(s_Screen[i] >> 16)};
        fwrite(color, 1, 3, file);
    }
    fclose(file);
}

int Port_Main(int argc, char **argv)
{
    const GraphicsDevice *graphics;
    GraphicsOptions options = {1, 0};
    const char *picture = "picture.ppm";
    const int isHidden = argc > 1 && !strcmp(argv[1], "--hidden");
    int i;
    Kernel_InitMemory();
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--picture"))
            picture = argv[i + 1];
    }
    if (isHidden)
        GraphicsSdl_ReadArguments(argc, argv);
    Need(isHidden ? SDL_Init(SDL_INIT_VIDEO) : Platform_Init(argc, argv), "no window");
    CheckMemory();
    graphics = isHidden ? GraphicsSdl_Open(0, &options) : Platform_GetGraphics(&options);
    Need(graphics != 0, "no graphics");
    s_Turn = SDL_CreateMutex();
    // Without a window OpenGL draws at once, and only the thread that opened it can do that.
    if (isHidden)
        DrawOnThread((void *)graphics);
    else
        Need(Platform_StartThread(DrawOnThread, (void *)graphics, 0x40000), "no thread");
    while (!__atomic_load_n(&s_IsDone, __ATOMIC_ACQUIRE)) {
        if (!isHidden) {
            Platform_PumpEvents();
            SDL_LockMutex(s_Turn);
            Platform_UpdatePicture();
            SDL_UnlockMutex(s_Turn);
        }
        Platform_Sleep(5000);
    }
    SavePicture(picture);
    Platform_Log("done");
    if (!isHidden)
        Platform_Shutdown();
    return 0;
}
