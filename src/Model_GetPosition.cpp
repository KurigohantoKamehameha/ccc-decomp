#include "game/model.h"
extern "C" {

typedef struct B B;
typedef struct Model Model;

struct B {
    char pad[0x70];
    char v[12];
};

extern void sceVfpuMemcpy(void *, const void *, unsigned);

extern void *Model_GetPosition(struct Model *s, void *dst)
{
    int new_var;
    new_var = 0x40;
    sceVfpuMemcpy(dst, (((char *)((B *)s->flags)) + new_var) + 0x30, 12);
    return dst;
}
}
