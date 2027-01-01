// The game and the display lists keep addresses in 32 bits. Every change between those and real pointers goes through here, so that a
// 64-bit version, where the game's memory may lie anywhere, only has to change this place.
// CCC_ADDRESS_START is for systems that keep the lowest 4 GB from programs: everything lies in the 4 GB behind it then. It has to be a
// multiple of 4 GB, because the game often only keeps the lower half of an address.
#ifndef PORT_ADDRESS_H
#define PORT_ADDRESS_H

#include <stdint.h>

#ifdef CCC_PROGRAM_PLACE
// There the program begins before the video memory. Much lower would be wrong: the game has sizes of 24 MB and more.
#define ADDRESS_FIRST CCC_PROGRAM_PLACE
#else
// From the video memory to the end of what Platform_NewLowMemory gives. The game also keeps sizes and -1 as pointers, which stay as they are.
#define ADDRESS_FIRST 0x04000000u
#endif
#if defined(CCC_ADDRESS_START)
#define HAS_ADDRESS_START 1
#else
#define CCC_ADDRESS_START 0
#define HAS_ADDRESS_START 0
#endif
#define ADDRESS_END 0x40000000u

static inline int Address_IsPlace(uint32_t number)
{
    return number >= ADDRESS_FIRST && number < ADDRESS_END;
}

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
    if (address > UINT32_MAX && address < (uint64_t)INT32_MIN && address - CCC_ADDRESS_START > UINT32_MAX)
        Address_DoesNotFit();
#endif
    return (uint32_t)(uintptr_t)pointer;
}

static inline uint32_t Address_OfFunction(void (*function)(void))
{
    return (uint32_t)(uintptr_t)function;
}

static inline void *Address_Get(uint32_t address)
{
#if HAS_ADDRESS_START
    if (Address_IsPlace(address))
        return (void *)(CCC_ADDRESS_START + (uintptr_t)address);
#endif
    return (void *)(uintptr_t)address;
}

static inline void (*Address_GetFunction(uint32_t address))(void)
{
    return (void (*)(void))Address_Get(address);
}

// The number may have been made wider already, or hold a whole address.
static inline void *Address_Open(intptr_t number)
{
#if HAS_ADDRESS_START
    const uint32_t address = (uint32_t)number;
    if ((number == (intptr_t)address || number == (int32_t)address) && Address_IsPlace(address))
        return Address_Get(address);
#endif
    return (void *)number;
}

#endif
