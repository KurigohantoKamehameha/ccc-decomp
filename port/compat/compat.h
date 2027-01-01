// Included before every original source file. Covers what the PSP compilers have and other compilers do not.
#ifndef PORT_COMPAT_H
#define PORT_COMPAT_H

// Selects the other half of include/game/dispatch.h.
#define CCC_PORT 1

// The highest byte of a number comes first here, so numbers from files are turned when they load.
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define CCC_BIG_ENDIAN 1
#endif

#if defined(_MSC_VER)
#define PORT_THREAD_LOCAL __declspec(thread)
#else
#define PORT_THREAD_LOCAL __thread
#endif

// Many files have inline helpers with the same name but another body. For GCC, -fno-weak keeps them apart.
// A global `new` cannot be private there. It gets another name, so that libraries in C++ keep the usual one.
#if defined(__clang__) && defined(__cplusplus) && !defined(PORT_OWN_CODE)
#define GLOBAL_INLINE __inline__
#define inline inline __attribute__((internal_linkage))
#ifdef __APPLE__
#define SYMBOL_OF(name) "_" name
#else
#define SYMBOL_OF(name) name
#endif
void *operator new(__SIZE_TYPE__) __asm__(SYMBOL_OF("Game_New"));
void *operator new[](__SIZE_TYPE__) __asm__(SYMBOL_OF("Game_NewArray"));
#endif

// Before the C files, which are compiled inside extern "C" on 64-bit systems
#ifndef __ASSEMBLER__
#include "game/ref.h"
#endif

// The game's heaps have to lie where graphics commands can reach them (port/psp/memory.c).
#define memalign Psp_Memalign

// The game also shortens a text in place, which only works when the copy runs forwards as on the PSP.
#define strcpy Port_CopyText
// Compilers for macOS call the system's own, with a wider size.
#define bzero Port_Clear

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

// Where x86 stops with an error and the PSP carries on, the game's code has to carry on too:
// - vectors marked as aligned to 16 bytes also lie in places that are not, such as FixedPool and script data;
// - a division by zero gives a quotient of -1 (1 for a negative number) and the number itself as the remainder.
// Other processors do not stop at either. "ds" keeps the assembler from expanding the macro inside itself.
#if (defined(__i386__) || defined(__x86_64__)) && !defined(__ASSEMBLER__)
__asm__(".ifndef port_moves\n.set port_moves, 1\n"
        ".macro movaps operands:vararg\n movups \\operands\n.endm\n"
        ".macro movdqa operands:vararg\n movdqu \\operands\n.endm\n"
        ".macro idivl by:vararg\n cmpl $0, \\by\n jne 771f\n movl %eax, %edx\n sarl $31, %eax\n andl $2, %eax\n"
        " decl %eax\n jmp 772f\n771: ds idivl \\by\n772:\n.endm\n"
        ".macro divl by:vararg\n cmpl $0, \\by\n jne 771f\n movl %eax, %edx\n movl $-1, %eax\n jmp 772f\n"
        "771: ds divl \\by\n772:\n.endm\n"
        ".macro idivw by:vararg\n cmpw $0, \\by\n jne 771f\n movw %ax, %dx\n sarw $15, %ax\n andw $2, %ax\n"
        " decw %ax\n jmp 772f\n771: ds idivw \\by\n772:\n.endm\n"
        ".macro divw by:vararg\n cmpw $0, \\by\n jne 771f\n movw %ax, %dx\n movw $-1, %ax\n jmp 772f\n"
        "771: ds divw \\by\n772:\n.endm\n"
        ".macro divb by:vararg\n cmpb $0, \\by\n jne 771f\n movb %al, %ah\n movb $-1, %al\n jmp 772f\n"
        "771: ds divb \\by\n772:\n.endm\n"
        ".macro idivb by:vararg\n cmpb $0, \\by\n jne 771f\n movb %al, %ah\n sarb $7, %al\n andb $2, %al\n"
        " decb %al\n jmp 772f\n771: ds idivb \\by\n772:\n.endm\n"
        ".endif\n");
#endif

#endif
