#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" {
typedef struct {
    char b[0x30];
} Quad0;

typedef struct {
    char b[0x50];
} Quad1;

typedef struct Src {
    float mtx[16];
    unsigned char c[4];
} Src;

extern unsigned int g_EffectColor;
extern Quad0 D_08A1F7C8;
extern Quad1 D_08A1F7F8;
void sceGuColor(void);
void *memcpy(void *, const void *, unsigned int);
void sceGuSetMatrix(int, const void *);
void sceGuTexOffset(float, float);
void *sceGuGetMemory(int);
void *sceVfpuMemcpy(void *, const void *, unsigned int);
void sceGuDrawArray(int, int, int, const void *, const void *);
void sceGuEnable(int);
void sceGuDisable(int);

void Particle_DrawShape(int a, int mode, int b, Src *s)
{
    Mat4 m;
    void *p;
    g_EffectColor = (s->c[1] << 8 | s->c[0]) | (s->c[3] << 24 | s->c[2] << 16);
    sceGuColor();
    Vfpu_Mat4Identity(&m);
    sceGuSetMatrix(3, &m);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuSetMatrix(2, s);
    switch (mode) {
    case 0: {
        Quad0 q;
        memcpy(&q, &D_08A1F7C8, sizeof(q));
        p = sceGuGetMemory(sizeof(q));
        sceVfpuMemcpy(p, &q, sizeof(q));
        sceGuDrawArray(4, 0x180, 4, 0, p);
        break;
    }
    case 1: {
        Quad1 q;
        memcpy(&q, &D_08A1F7F8, sizeof(q));
        p = sceGuGetMemory(sizeof(q));
        sceVfpuMemcpy(p, &q, sizeof(q));
        sceGuEnable(9);
        sceGuDrawArray(4, 0x183, 4, 0, p);
        sceGuDisable(9);
        break;
    }
    }
}
}
