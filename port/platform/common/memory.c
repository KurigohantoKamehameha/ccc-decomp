// Memory at the addresses the game expects.
#define _GNU_SOURCE
#include "../platform.h"

#ifdef _WIN32
#include <windows.h>

void *Platform_ReserveMemory(uint32_t address, uint32_t size)
{
    return VirtualAlloc((void *)(uintptr_t)address, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
}
#else
#include <sys/mman.h>

void *Platform_ReserveMemory(uint32_t address, uint32_t size)
{
    void *wanted = (void *)(uintptr_t)address;
    void *got = mmap(wanted, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    return got == wanted ? got : 0;
}
#endif
