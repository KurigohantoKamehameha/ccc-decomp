// The game and the display lists keep addresses in 32 bits. Every change between those and real pointers goes through here, so that a
// 64-bit version, where the game's memory may lie anywhere, only has to change this place.
#ifndef PORT_ADDRESS_H
#define PORT_ADDRESS_H

#include <stdint.h>

#ifdef CCC_CHECK_ADDRESSES
#ifdef __cplusplus
extern "C"
#endif
void Address_DoesNotFit(void);
#endif

static inline uint32_t Address_Of(const void *pointer)
{
#ifdef CCC_CHECK_ADDRESSES
    // Small negative numbers mean "none" in some places of the game.
    const uint64_t address = (uintptr_t)pointer;
    if (address > UINT32_MAX && address < (uint64_t)INT32_MIN)
        Address_DoesNotFit();
#endif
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
