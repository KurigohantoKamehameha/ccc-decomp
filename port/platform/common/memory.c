// Memory at the addresses the game expects.
#define _GNU_SOURCE
#include "../../psp/address.h"
#include "../platform.h"

#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>

#define STRINGIFY_VALUE(value) #value
#define STRINGIFY(value) STRINGIFY_VALUE(value)

// Windows puts its own data into low memory before the program starts, but the program itself comes first. So the program
// claims everything up to the end of the game's memory as one empty section; it takes no space in the file.
#define PROGRAM_START 0x00400000
#define GAME_MEMORY_END 0x0F000000
#ifdef _WIN64
#define SYMBOL "g_GameMemory"
#else
#define SYMBOL "_g_GameMemory"
#endif
__asm__(".section .game,\"bw\"\n"
        ".globl " SYMBOL "\n" SYMBOL ": .space " STRINGIFY(GAME_MEMORY_END) " - " STRINGIFY(PROGRAM_START) "\n"
        ".text\n");
extern char g_GameMemory[];

void *Platform_ReserveMemory(uint32_t address, uint32_t size)
{
    uintptr_t start = (uintptr_t)g_GameMemory;
    if (address < start || address + size > start + (GAME_MEMORY_END - PROGRAM_START))
        return 0;
    return (void *)(uintptr_t)address;
}
#else
#include <sys/mman.h>

// The system puts the heap at a random place behind the program, which could be in the game's main memory. So that part belongs
// to the program: an empty section that port/cmake/ places at its address.
__asm__(".section .game,\"aw\",@nobits\n"
        ".globl g_GameMemory\n"
        "g_GameMemory: .space 0x04000000\n"
        "g_GameMemoryEnd:\n"
        ".text\n");
extern char g_GameMemory[];
extern char g_GameMemoryEnd[];

void *Platform_ReserveMemory(uint32_t address, uint32_t size)
{
    char *wanted = Address_Get(address);
    void *got;
    if (wanted >= g_GameMemory && wanted + size <= g_GameMemoryEnd)
        return wanted;
    got = mmap(wanted, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    return got == wanted ? got : 0;
}
#endif

#if __SIZEOF_POINTER__ == 4
void *Platform_NewLowMemory(size_t size)
{
    return calloc(1, size);
}

void Platform_DeleteLowMemory(void *memory, size_t size)
{
    (void)size;
    free(memory);
}
#else
#define LOW_END 0x40000000u

#ifdef _WIN32
// Drivers fill low memory with their own buffers while the game runs. So the program holds what is free there from the start, in a few
// large areas, and gives it out itself. What is only held takes no memory.
#define HELD_START 0x24000000u
#define UNIT 0x10000u
#define UNIT_COUNT ((LOW_END - HELD_START) / UNIT)
#define LEAST_AREA 0x100000u

typedef enum UnitState { UNIT_FOREIGN, UNIT_FREE, UNIT_USED } UnitState;

static uint8_t s_Units[UNIT_COUNT];
// The first unit of each area. One piece of memory cannot lie in two of them.
static uint8_t s_IsAreaStart[UNIT_COUNT];
static SRWLOCK s_UnitLock = SRWLOCK_INIT;

__attribute__((constructor)) static void HoldLowMemory(void)
{
    uint32_t at = HELD_START, size, i;
    while (at < LOW_END) {
        for (size = LOW_END - at; size >= LEAST_AREA; size = size / 2 & ~(UNIT - 1)) {
            if (VirtualAlloc((void *)(uintptr_t)at, size, MEM_RESERVE, PAGE_NOACCESS))
                break;
        }
        if (size < LEAST_AREA) {
            at += LEAST_AREA;
            continue;
        }
        s_IsAreaStart[(at - HELD_START) / UNIT] = 1;
        for (i = 0; i < size / UNIT; i++)
            s_Units[(at - HELD_START) / UNIT + i] = UNIT_FREE;
        at += size;
    }
}

static uint32_t CountUnits(size_t size)
{
    return size ? (uint32_t)((size + UNIT - 1) / UNIT) : 1;
}

static void *TakeUnits(uint32_t count)
{
    uint32_t i, length = 0;
    for (i = 0; i < UNIT_COUNT; i++) {
        void *memory;
        length = s_Units[i] != UNIT_FREE ? 0 : s_IsAreaStart[i] ? 1 : length + 1;
        if (length < count)
            continue;
        memory = (void *)(uintptr_t)(HELD_START + (i + 1 - count) * UNIT);
        if (!VirtualAlloc(memory, count * UNIT, MEM_COMMIT, PAGE_READWRITE))
            return 0;
        memset(&s_Units[i + 1 - count], UNIT_USED, count);
        return memory;
    }
    return 0;
}

void *Platform_NewLowMemory(size_t size)
{
    void *memory = 0;
    if (size > LOW_END - HELD_START)
        return 0;
    AcquireSRWLockExclusive(&s_UnitLock);
    memory = TakeUnits(CountUnits(size));
    ReleaseSRWLockExclusive(&s_UnitLock);
    return memory;
}

void Platform_DeleteLowMemory(void *memory, size_t size)
{
    if (!memory)
        return;
    AcquireSRWLockExclusive(&s_UnitLock);
    VirtualFree(memory, CountUnits(size) * UNIT, MEM_DECOMMIT);
    memset(&s_Units[((uintptr_t)memory - HELD_START) / UNIT], UNIT_FREE, CountUnits(size));
    ReleaseSRWLockExclusive(&s_UnitLock);
}
#else
#define LOW_START 0x10000000u
#define LOW_STEP 0x10000u

void *Platform_NewLowMemory(size_t size)
{
    uint32_t at;
    for (at = LOW_START; at + size <= LOW_END; at += LOW_STEP) {
        void *got = mmap(Address_Get(at), size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
        if (got == Address_Get(at))
            return got;
        if (got != MAP_FAILED)
            munmap(got, size);
    }
    return 0;
}

void Platform_DeleteLowMemory(void *memory, size_t size)
{
    if (memory)
        munmap(memory, size);
}
#endif
#endif
