#include "game/emitter.h"
#include "game/particle_pool_funcs.h"

typedef struct Obj {
    char pad00[0x23D];
    signed char b0 : 3, drawn : 1, b4 : 4;
    short node;
} Obj;
#ifdef __cplusplus
extern "C" {
#endif
unsigned char Particle_CheckVisibleBillboard(Obj *, Emitter *, int *, int);
unsigned char Particle_CheckVisibleScreen(Obj *, Emitter *, int *);
unsigned char Particle_CheckVisibleModel(Obj *, Emitter *, int *);
unsigned char Particle_CheckVisibleTrail(Obj *, Emitter *, int *, int);
unsigned char Particle_GetDepth(Obj *, Emitter *, int *, int);

unsigned char Particle_CheckVisible(Particle *particle, Emitter *emitter, int z)
{
    Obj *object = (Obj *)particle;
    int *a = (int *)ParticlePool_GetMatrixOrNull(object->node);
    unsigned char r = 0;
    if (!(emitter->flags & 1)) {
        switch (emitter->kind) {
        case 0:
        case 4:
        case 6:
            if (!(emitter->flags & 0x10))
                r = Particle_CheckVisibleBillboard(object, emitter, a, z);
            else
                r = Particle_CheckVisibleScreen(object, emitter, a);
            break;
        case 2:
            if (!(emitter->flags & 0x10))
                r = Particle_CheckVisibleModel(object, emitter, a);
            else
                r = Particle_CheckVisibleScreen(object, emitter, a);
            break;
        case 1:
            r = Particle_CheckVisibleTrail(object, emitter, a, z);
            break;
        case 5:
            r = Particle_GetDepth(object, emitter, a, z);
            break;
        case 3:
        case 7:
            break;
        }
        object->drawn = r & 0xFF;
    }
    return r;
}
#ifdef __cplusplus
}
#endif
