// Memory at the addresses the game expects.
#define _GNU_SOURCE
#include "../platform.h"

#ifdef _WIN32
#define STRINGIFY_VALUE(value) #value
#define STRINGIFY(value) STRINGIFY_VALUE(value)

// Windows puts its own data into low memory before the program starts, but the program itself comes first. So the program
// claims everything up to the end of the game's memory as one empty section; it takes no space in the file.
#define PROGRAM_START 0x00400000
#define GAME_MEMORY_END 0x0F000000
__asm__(".section .game,\"bw\"\n"
        ".globl _g_GameMemory\n"
        "_g_GameMemory: .space " STRINGIFY(GAME_MEMORY_END) " - " STRINGIFY(PROGRAM_START) "\n"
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
