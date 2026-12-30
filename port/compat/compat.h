// Included before every original source file. Covers what the PSP compilers have and other compilers do not.
#ifndef PORT_COMPAT_H
#define PORT_COMPAT_H

// Selects the other half of include/game/dispatch.h.
#define CCC_PORT 1

#if defined(_MSC_VER)
#define PORT_THREAD_LOCAL __declspec(thread)
#else
#define PORT_THREAD_LOCAL __thread
#endif

// The game's heaps have to lie where graphics commands can reach them (port/psp/memory.c).
#define memalign Psp_Memalign

#define __builtin_allegrex_abs_s(x) __builtin_fabsf(x)
#define __builtin_allegrex_sqrt_s(x) __builtin_sqrtf(x)
#define __builtin_allegrex_min(a, b) ((a) < (b) ? (a) : (b))
#define __builtin_allegrex_max(a, b) ((a) > (b) ? (a) : (b))
#define __builtin_allegrex_clz(x) ((x) ? __builtin_clz(x) : 32)
#define __builtin_allegrex_cache(op, address) ((void)(address))
#define PORT_BITS(size) ((size) >= 32 ? 0xFFFFFFFFu : (1u << (size)) - 1u)
#define __builtin_allegrex_ext(x, pos, size) (((unsigned int)(x) >> (pos)) & PORT_BITS(size))
#define __builtin_allegrex_ins(to, from, pos, size)                                                                    \
    (((unsigned int)(to) & ~(PORT_BITS(size) << (pos))) | (((unsigned int)(from) & PORT_BITS(size)) << (pos)))

#endif
