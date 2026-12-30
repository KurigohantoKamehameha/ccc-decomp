// Display lists. Follows the commands the game writes, keeps their values and calls back at its signals.
#include "../platform/platform.h"
#include "ge.h"
#include "kernel.h"

#include <string.h>

#define MAX_LISTS 64
#define MAX_CALLS 8
#define FIRST_LIST 0x35000000
#define ERROR_BAD_LIST ((int)0x80000100)
#define ADDRESS_MASK 0x0FFFFFFC
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272

enum {
    SIGNAL_SUSPEND = 1,
    SIGNAL_CONTINUE = 2,
    SIGNAL_PAUSE = 3,
    SIGNAL_JUMP = 0x10,
    SIGNAL_CALL = 0x11,
    SIGNAL_RETURN = 0x12
};

typedef struct GeCallbacks {
    void (*signal)(int, void *, void *);
    void *signalArgument;
    void (*finish)(int, void *, void *);
    void *finishArgument;
} GeCallbacks;

typedef struct GeList {
    uint32_t at;
    uint32_t stall;
    uint32_t base;
    uint32_t offset;
    uint32_t calls[MAX_CALLS];
    int depth;
    int hasCallbacks;
    int done;
} GeList;

GeState g_Ge;
static GeCallbacks s_Callbacks;
static GeList s_Lists[MAX_LISTS];
static int s_NextList;
static int s_FrameCount;
static int s_DrawCount;
static int s_VertexCount;

void Ge_LogTotals(void)
{
    Kernel_Log("%d frames, %d draw commands, %d vertices", s_FrameCount, s_DrawCount, s_VertexCount);
}

static uint32_t ReadCommand(uint32_t address)
{
    if (!Kernel_IsGameAddress(address)) {
        Kernel_Log("display list at %08X", (unsigned int)address);
        Platform_Fatal("a display list left the game's memory");
    }
    return *(const uint32_t *)(uintptr_t)address;
}

static void Call(GeList *list, uint32_t target)
{
    if (list->depth == MAX_CALLS)
        Platform_Fatal("a display list calls too deep");
    list->calls[list->depth++] = list->at;
    list->at = target;
}

static void Return(GeList *list)
{
    if (!list->depth)
        Platform_Fatal("a display list returns without a call");
    list->at = list->calls[--list->depth];
}

static void HandleSignal(GeList *list, uint32_t signal, uint32_t end)
{
    uint32_t target = ((signal & 0xFFFF) << 16 | (end & 0xFFFF)) & ADDRESS_MASK;
    switch (signal >> 16 & 0xFF) {
    case SIGNAL_SUSPEND:
    case SIGNAL_CONTINUE:
    case SIGNAL_PAUSE:
        if (list->hasCallbacks && s_Callbacks.signal)
            Kernel_RunInterrupt(s_Callbacks.signal, signal & 0xFFFF, s_Callbacks.signalArgument, (void *)(uintptr_t)list->at);
        break;
    case SIGNAL_JUMP:
        list->at = target;
        break;
    case SIGNAL_CALL:
        Call(list, target);
        break;
    case SIGNAL_RETURN:
        Return(list);
        break;
    default:
        Kernel_Log("display list signal %02X is not written", (unsigned int)(signal >> 16 & 0xFF));
        break;
    }
}

// Matrices come one number at a time; the index moves on by itself.
static void StoreNumber(int indexRegister, float *matrix, uint32_t count, uint32_t command)
{
    uint32_t index = Ge_Bits(indexRegister, 0, 7);
    if (index < count)
        matrix[index] = Ge_ToFloat(command);
    g_Ge.regs[indexRegister]++;
}

static void RunList(GeList *list)
{
    uint32_t previous = 0;
    while (!list->done && list->at != list->stall) {
        uint32_t command = ReadCommand(list->at);
        uint32_t address = ((list->base & 0x0F000000) | (command & 0xFFFFFF)) + list->offset;
        uint32_t target = address & ADDRESS_MASK;
        list->at += 4;
        g_Ge.regs[command >> 24] = command;
        switch (command >> 24) {
        case GE_JUMP:
            list->at = target;
            break;
        case GE_CALL:
            Call(list, target);
            break;
        case GE_RETURN:
            Return(list);
            break;
        case GE_BASE:
            list->base = command << 8;
            break;
        case GE_OFFSET:
            list->offset = command << 8;
            break;
        case GE_ORIGIN:
            list->offset = list->at - 4;
            break;
        case GE_END:
            Raster_Flush();
            if (previous >> 24 == GE_SIGNAL)
                HandleSignal(list, previous, command);
            else if (previous >> 24 == GE_FINISH) {
                list->done = 1;
                if (list->hasCallbacks && s_Callbacks.finish)
                    Kernel_RunInterrupt(
                        s_Callbacks.finish, previous & 0xFFFF, s_Callbacks.finishArgument, (void *)(uintptr_t)list->at);
            }
            break;
        case GE_PRIMITIVE:
            s_DrawCount++;
            s_VertexCount += command & 0xFFFF;
            Vertex_Draw(command >> 16 & 7, command & 0xFFFF);
            break;
        case GE_VERTEX_ADDRESS:
            g_Ge.vertices = address;
            break;
        case GE_INDEX_ADDRESS:
            g_Ge.indices = address;
            break;
        case GE_WORLD_DATA:
            StoreNumber(GE_WORLD_INDEX, g_Ge.world, 12, command);
            break;
        case GE_VIEW_DATA:
            StoreNumber(GE_VIEW_INDEX, g_Ge.view, 12, command);
            break;
        case GE_PROJECTION_DATA:
            StoreNumber(GE_PROJECTION_INDEX, g_Ge.projection, 16, command);
            break;
        case GE_TEXTURE_MATRIX_DATA:
            StoreNumber(GE_TEXTURE_MATRIX_INDEX, g_Ge.textureMatrix, 12, command);
            break;
        case GE_BONE_DATA:
            StoreNumber(GE_BONE_INDEX, g_Ge.bones, 8 * 12, command);
            break;
        case GE_LOAD_PALETTE:
            Raster_LoadPalette();
            break;
        case GE_COPY_START:
            Raster_Copy();
            break;
        case GE_BEZIER:
        case GE_SPLINE:
            Kernel_Log("curved surfaces are not written");
            break;
        // A box jump skips what cannot be seen; drawing it anyway is right, only slower.
        case GE_BOX_JUMP:
        default:
            break;
        }
        previous = command;
    }
}

void *sceGeEdramGetAddr(void)
{
    return (void *)(uintptr_t)Kernel_GetVideoMemory();
}

int sceGeSetCallback(const GeCallbacks *callbacks)
{
    s_Callbacks = *callbacks;
    return 0;
}

int sceGeUnsetCallback(int id)
{
    (void)id;
    memset(&s_Callbacks, 0, sizeof(s_Callbacks));
    return 0;
}

int sceGeListEnQueue(const void *start, const void *stall, int callbacks, void *option)
{
    int id = s_NextList++ % MAX_LISTS;
    GeList *list = &s_Lists[id];
    (void)option;
    memset(list, 0, sizeof(*list));
    list->at = (uint32_t)(uintptr_t)start;
    list->stall = (uint32_t)(uintptr_t)stall;
    list->hasCallbacks = callbacks >= 0;
    RunList(list);
    Kernel_Enter();
    return FIRST_LIST + id;
}

int sceGeListUpdateStallAddr(int id, const void *stall)
{
    if (id < FIRST_LIST || id >= FIRST_LIST + MAX_LISTS)
        return ERROR_BAD_LIST;
    s_Lists[id - FIRST_LIST].stall = (uint32_t)(uintptr_t)stall;
    RunList(&s_Lists[id - FIRST_LIST]);
    Kernel_Enter();
    return 0;
}

// Lists run as soon as they are given; only their shapes may still wait.
int sceGeListSync(int id, int mode)
{
    (void)id;
    (void)mode;
    Raster_Flush();
    return 0;
}

int sceGeDrawSync(int mode)
{
    (void)mode;
    Raster_Flush();
    return 0;
}

int sceDisplaySetMode(int mode, int width, int height)
{
    (void)mode;
    (void)width;
    (void)height;
    return 0;
}

int sceDisplaySetFrameBuf(const void *frame, int stride, int format, int when)
{
    static uint32_t picture[SCREEN_WIDTH * SCREEN_HEIGHT];
    const uint8_t *from = frame;
    int x, y;
    (void)when;
    s_FrameCount++;
    if (!frame)
        return 0;
    Raster_Flush();
    for (y = 0; y < SCREEN_HEIGHT; y++) {
        for (x = 0; x < SCREEN_WIDTH; x++) {
            int at = y * stride + x;
            uint32_t pixel = format == GE_FORMAT_8888 ? ((const uint32_t *)from)[at] : ((const uint16_t *)from)[at];
            picture[y * SCREEN_WIDTH + x] = Ge_Unpack(pixel, format);
        }
    }
    Platform_Present(picture, SCREEN_WIDTH, SCREEN_HEIGHT);
    return 0;
}
