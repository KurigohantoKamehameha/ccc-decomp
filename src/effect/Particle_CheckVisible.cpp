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

unsigned char Particle_CheckVisible(Particle *particle, Emitter *emitter, int outDepth)
{
    Obj *object = (Obj *)particle;
    int *matrix = (int *)ParticlePool_GetMatrixOrNull(object->node);
    unsigned char visible = 0;
    if (!(emitter->flags & 1)) {
        switch (emitter->kind) {
        case 0:
        case 4:
        case 6:
            if (!(emitter->flags & 0x10))
                visible = Particle_CheckVisibleBillboard(object, emitter, matrix, outDepth);
            else
                visible = Particle_CheckVisibleScreen(object, emitter, matrix);
            break;
        case 2:
            if (!(emitter->flags & 0x10))
                visible = Particle_CheckVisibleModel(object, emitter, matrix);
            else
                visible = Particle_CheckVisibleScreen(object, emitter, matrix);
            break;
        case 1:
            visible = Particle_CheckVisibleTrail(object, emitter, matrix, outDepth);
            break;
        case 5:
            visible = Particle_GetDepth(object, emitter, matrix, outDepth);
            break;
        case 3:
        case 7:
            break;
        }
        object->drawn = visible & 0xFF;
    }
    return visible;
}
#ifdef __cplusplus
}
#endif
