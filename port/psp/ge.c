// Display lists. Follows the commands the game writes and calls back at its signals. Nothing is drawn yet.
#include "../platform/platform.h"
#include "kernel.h"

#include <string.h>

#define MAX_LISTS 64
#define MAX_CALLS 8
#define FIRST_LIST 0x35000000
#define ERROR_BAD_LIST ((int)0x80000100)
#define ADDRESS_MASK 0x0FFFFFFC

enum {
    GE_PRIMITIVE = 0x04,
    GE_JUMP = 0x08,
    GE_BOX_JUMP = 0x09,
    GE_CALL = 0x0A,
    GE_RETURN = 0x0B,
    GE_END = 0x0C,
    GE_SIGNAL = 0x0E,
    GE_FINISH = 0x0F,
    GE_BASE = 0x10,
    GE_OFFSET = 0x13,
    GE_ORIGIN = 0x14
};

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

static void RunList(GeList *list)
{
    uint32_t previous = 0;
    while (!list->done && list->at != list->stall) {
        uint32_t command = ReadCommand(list->at);
        uint32_t target = (((list->base & 0x0F000000) | (command & 0xFFFFFF)) + list->offset) & ADDRESS_MASK;
        list->at += 4;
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

// Lists run as soon as they are given, so none is ever waited for.
int sceGeListSync(int id, int mode)
{
    (void)id;
    (void)mode;
    return 0;
}

int sceGeDrawSync(int mode)
{
    (void)mode;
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
    (void)frame;
    (void)stride;
    (void)format;
    (void)when;
    s_FrameCount++;
    Platform_Present();
    return 0;
}
