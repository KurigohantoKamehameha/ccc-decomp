// The originals are C functions that take the address of the result. Other compilers return a class in another way, so
// these are written with the type their callers see.
#include "vfpu.h"

#include "game/vfpu_funcs.h"

extern "C" PORT_THREAD_LOCAL VfpuState g_Vfpu;
PORT_THREAD_LOCAL VfpuState g_Vfpu;

struct Pair {
    float x, y;
};

Vec2Result Vfpu_Vec2Add(const void *a, const void *b)
{
    const Pair *p = (const Pair *)a, *q = (const Pair *)b;
    return Vec2Result(p->x + q->x, p->y + q->y);
}

Vec2Result Vfpu_Vec2Sub(const void *a, const void *b)
{
    const Pair *p = (const Pair *)a, *q = (const Pair *)b;
    return Vec2Result(p->x - q->x, p->y - q->y);
}

Vec2Result Vfpu_Vec2Scale(const void *a, float scale)
{
    const Pair *p = (const Pair *)a;
    return Vec2Result(p->x * scale, p->y * scale);
}

void sceVfpuMemcpy(unsigned int *to, const unsigned int *from, int size)
{
    __builtin_memcpy(to, from, size);
}

unsigned char *sceVfpuMemset(unsigned char *to, int value, int size)
{
    return (unsigned char *)__builtin_memset(to, value, size);
}
