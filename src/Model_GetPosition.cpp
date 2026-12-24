#include "game/model.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"
extern "C" {
typedef struct B B;
typedef struct Model Model;

struct B {
    char pad[0x70];
    char v[12];
};

extern void *Model_GetPosition(Model *s, void *dst)
{
    int new_var;
    new_var = 0x40;
    sceVfpuMemcpy((unsigned int *)dst, (const unsigned int *)((((char *)((B *)s->flags)) + new_var) + 0x30), 12);
    return dst;
}
}
