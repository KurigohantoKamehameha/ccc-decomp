#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
typedef struct Mtx {
    float m[16];
    int pad[4];
} Mtx;

extern Mtx *D_08AF08F8;
int ParticlePool_InitList(int a, int n);
void sceVfpuMemset(void *p, int c, int n);

char *ParticlePool_Init(int a, int n)
{
    int i;
    int size;
    D_08AF08F8 = (Mtx *)((ParticlePool_InitList(a, n) + 0x1F) & ~0x1F);
    size = n * sizeof(Mtx);
    sceVfpuMemset(D_08AF08F8, 0, size);
    for (i = 0; i < n; i++)
        Vfpu_Mat4Identity(&D_08AF08F8[i]);
    return (char *)(Mtx *)((char *)D_08AF08F8 + size);
}
}
