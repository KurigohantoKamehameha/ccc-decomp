#include "game/emitter.h"
struct Particle;

typedef struct Obj {
    char pad00[0x23D];
    signed char b0 : 3, drawn : 1, b4 : 4;
    short node;
} Obj;
#ifdef __cplusplus
extern "C" {
#endif
int *ParticlePool_GetMatrixOrNull(int);
unsigned char Particle_CheckVisibleBillboard(Obj *, Emitter *, int *, int);
unsigned char Particle_CheckVisibleScreen(Obj *, Emitter *, int *);
unsigned char Particle_CheckVisibleModel(Obj *, Emitter *, int *);
unsigned char Particle_CheckVisibleTrail(Obj *, Emitter *, int *, int);
unsigned char Particle_GetDepth(Obj *, Emitter *, int *, int);

unsigned char Particle_CheckVisible(Particle *particle, Emitter *s, int z)
{
    Obj *o = (Obj *)particle;
    int *a = ParticlePool_GetMatrixOrNull(o->node);
    unsigned char r = 0;
    if (!(s->flags & 1)) {
        switch (s->kind) {
        case 0:
        case 4:
        case 6:
            if (!(s->flags & 0x10))
                r = Particle_CheckVisibleBillboard(o, s, a, z);
            else
                r = Particle_CheckVisibleScreen(o, s, a);
            break;
        case 2:
            if (!(s->flags & 0x10))
                r = Particle_CheckVisibleModel(o, s, a);
            else
                r = Particle_CheckVisibleScreen(o, s, a);
            break;
        case 1:
            r = Particle_CheckVisibleTrail(o, s, a, z);
            break;
        case 5:
            r = Particle_GetDepth(o, s, a, z);
            break;
        case 3:
        case 7:
            break;
        }
        o->drawn = r & 0xFF;
    }
    return r;
}
#ifdef __cplusplus
}
#endif
