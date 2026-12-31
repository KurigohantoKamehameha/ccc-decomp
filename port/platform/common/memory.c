// Memory at the addresses the game expects.
#define _GNU_SOURCE
#include "../platform.h"

#include <stdlib.h>

#ifdef _WIN32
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
    void *wanted = (void *)(uintptr_t)address;
    void *got;
    if (address >= (uintptr_t)g_GameMemory && address + size <= (uintptr_t)g_GameMemoryEnd)
        return wanted;
    got = mmap(wanted, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    return got == wanted ? got : 0;
}
#endif

#if defined(_WIN32) || __SIZEOF_POINTER__ == 4
// A 64-bit program for Windows is built for low addresses only.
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
#define LOW_START 0x10000000u
#define LOW_END 0x40000000u
#define LOW_STEP 0x10000u

void *Platform_NewLowMemory(size_t size)
{
    uintptr_t at;
    for (at = LOW_START; at + size <= LOW_END; at += LOW_STEP) {
        void *got = mmap((void *)at, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
        if (got == (void *)at)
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
