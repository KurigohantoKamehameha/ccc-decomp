#include "game/effect_globals.h"
#include "game/libc_funcs.h"
#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct Quad0 {
    char b[0x30];
} Quad0;

typedef struct Quad1 {
    char b[0x50];
} Quad1;

extern Quad0 D_08A1F7C8;
extern Quad1 D_08A1F7F8;
void sceGuColor(void);
void sceGuSetMatrix(int, const void *);
void sceGuTexOffset(float, float);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, const void *, const void *);
void sceGuEnable(int);
void sceGuDisable(int);

void Particle_DrawShape(Particle *particle, int mode, int node, void *matrix)
{
    Mat4 identity;
    void *verts;
    g_EffectColor = (((ParticleNode *)matrix)->color[1] << 8 | ((ParticleNode *)matrix)->color[0]) |
                    (((ParticleNode *)matrix)->color[3] << 24 | ((ParticleNode *)matrix)->color[2] << 16);
    sceGuColor();
    Vfpu_Mat4Identity(&identity);
    sceGuSetMatrix(3, &identity);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuSetMatrix(2, &((ParticleNode *)matrix)->matrix);
    switch (mode) {
    case 0: {
        Quad0 quad;
        memcpy(&quad, &D_08A1F7C8, sizeof(quad));
        verts = sceGuGetMemory(sizeof(quad));
        sceVfpuMemcpy((unsigned int *)verts, (const unsigned int *)&quad, sizeof(quad));
        sceGuDrawArray(4, 0x180, 4, 0, verts);
        break;
    }
    case 1: {
        Quad1 quad;
        memcpy(&quad, &D_08A1F7F8, sizeof(quad));
        verts = sceGuGetMemory(sizeof(quad));
        sceVfpuMemcpy((unsigned int *)verts, (const unsigned int *)&quad, sizeof(quad));
        sceGuEnable(9);
        sceGuDrawArray(4, 0x183, 4, 0, verts);
        sceGuDisable(9);
        break;
    }
    }
}
}
