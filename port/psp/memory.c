// The PSP's memory. Graphics commands hold 28-bit addresses, so everything the game can draw from has to lie below 256 MB.
#include "kernel.h"
#include "address.h"

#include "../platform/platform.h"

#include <string.h>

#define VIDEO_ADDRESS 0x04000000
#define VIDEO_SIZE 0x00200000
// The texture of a movie starts in the last megabyte and has more rows than the movie, so it reaches beyond the end.
#define VIDEO_SIZE_WITH_REST 0x00300000
#define MAIN_ADDRESS 0x0B000000
#define MAIN_SIZE 0x04000000
#define VOLATILE_SIZE 0x00400000
// No system puts a program lower. It holds the pictures and tables of the game that are not in its files.
#define PROGRAM_ADDRESS 0x00400000
#define MAX_BLOCKS 64
#define GRAPHICS_LIMIT 0x10000000

typedef struct Block {
    KernelObject object;
    uint32_t address;
    uint32_t size;
} Block;

// Sorted by address.
static struct {
    uint32_t address, size;
} s_Used[MAX_BLOCKS];
static int s_UsedCount;
static uint32_t s_Volatile;

extern char g_PortBss[];

void Kernel_InitMemory(void)
{
    if (!Platform_ReserveMemory(VIDEO_ADDRESS, VIDEO_SIZE_WITH_REST) || !Platform_ReserveMemory(MAIN_ADDRESS, MAIN_SIZE))
        Platform_Fatal("the memory the game needs is taken");
    if ((uintptr_t)g_PortBss - CCC_ADDRESS_START >= GRAPHICS_LIMIT)
        Platform_Fatal("the program was loaded above 256 MB, where graphics commands cannot reach its data");
}

uint32_t Kernel_GetVideoMemory(void)
{
    return VIDEO_ADDRESS;
}

int Kernel_IsGameAddress(uint32_t address)
{
    return (address >= VIDEO_ADDRESS && address < VIDEO_ADDRESS + VIDEO_SIZE) ||
           (address >= MAIN_ADDRESS && address < MAIN_ADDRESS + MAIN_SIZE) ||
           (address >= PROGRAM_ADDRESS && address < MAIN_ADDRESS);
}

static uint32_t Take(uint32_t size, uint32_t alignment)
{
    uint32_t start = MAIN_ADDRESS;
    int i;
    if (s_UsedCount == MAX_BLOCKS)
        return 0;
    for (i = 0; i <= s_UsedCount; i++) {
        uint32_t end = i < s_UsedCount ? s_Used[i].address : MAIN_ADDRESS + MAIN_SIZE;
        start = (start + alignment - 1) & ~(alignment - 1);
        if (start <= end && end - start >= size) {
            memmove(&s_Used[i + 1], &s_Used[i], (s_UsedCount - i) * sizeof(s_Used[0]));
            s_Used[i].address = start;
            s_Used[i].size = size;
            s_UsedCount++;
            return start;
        }
        if (i < s_UsedCount)
            start = s_Used[i].address + s_Used[i].size;
    }
    return 0;
}

static void Release(uint32_t address)
{
    int i;
    for (i = 0; i < s_UsedCount; i++) {
        if (s_Used[i].address == address) {
            s_UsedCount--;
            memmove(&s_Used[i], &s_Used[i + 1], (s_UsedCount - i) * sizeof(s_Used[0]));
            return;
        }
    }
}

// The game's C library function: its heaps come from here. compat.h renames it, as the machine's own would give a high address.
void *Psp_Memalign(unsigned int alignment, unsigned int size)
{
    return Address_Get(Take(size, alignment));
}

int sceKernelAllocPartitionMemory(int partition, const char *name, int type, unsigned int size, unsigned int alignment)
{
    uint32_t address = Take(size, alignment < 256 ? 256 : alignment);
    Block *block;
    (void)partition;
    (void)type;
    if (!address)
        return KERNEL_ERROR_NO_MEMORY;
    block = Kernel_NewObject(KERNEL_BLOCK, name, sizeof(Block));
    block->address = address;
    block->size = size;
    return block->object.id;
}

int sceKernelFreePartitionMemory(int id)
{
    Block *block = Kernel_FindObject(KERNEL_BLOCK, id);
    if (!block)
        return KERNEL_ERROR_UNKNOWN_BLOCK;
    Release(block->address);
    Kernel_DeleteObject(block);
    return 0;
}

void *sceKernelGetBlockHeadAddr(int id)
{
    Block *block = Kernel_FindObject(KERNEL_BLOCK, id);
    return block ? Address_Get(block->address) : 0;
}

// 4 MB the system lends to the game while no system dialog needs them.
int sceKernelVolatileMemLock(int type, uint32_t *address, int *size)
{
    (void)type;
    if (!s_Volatile)
        s_Volatile = Take(VOLATILE_SIZE, 64);
    *address = s_Volatile;
    *size = VOLATILE_SIZE;
    return s_Volatile ? 0 : KERNEL_ERROR_NO_MEMORY;
}

int sceKernelVolatileMemUnlock(int type)
{
    (void)type;
    Release(s_Volatile);
    s_Volatile = 0;
    return 0;
}

void sceKernelDcacheWritebackRange(const void *address, unsigned int size)
{
    (void)address;
    (void)size;
}

void *sceKernelMemcpy(void *to, const void *from, unsigned int size)
{
    return memmove(to, from, size);
}

void *sceKernelMemset(void *to, int value, unsigned int size)
{
    return memset(to, value, size);
}
