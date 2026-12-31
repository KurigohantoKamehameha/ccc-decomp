// The game and the display lists keep addresses in 32 bits. Every change between those and real pointers goes through here, so that a
// 64-bit version, where the game's memory may lie anywhere, only has to change this place.
#ifndef PORT_ADDRESS_H
#define PORT_ADDRESS_H

#include <stdint.h>

static inline uint32_t Address_Of(const void *pointer)
{
    return (uint32_t)(uintptr_t)pointer;
}

static inline uint32_t Address_OfFunction(void (*function)(void))
{
    return (uint32_t)(uintptr_t)function;
}

static inline void (*Address_GetFunction(uint32_t address))(void)
{
    return (void (*)(void))(uintptr_t)address;
}

static inline void *Address_Get(uint32_t address)
{
    return (void *)(uintptr_t)address;
}

#endif
