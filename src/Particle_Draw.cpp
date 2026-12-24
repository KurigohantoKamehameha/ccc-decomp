#include "game/particle.h"
#include "game/emitter.h"

extern "C" {
void Particle_DrawQuad(Particle *, Emitter *, int);
void Particle_DrawPoint(Particle *, Emitter *, int);
void Particle_DrawModel(Particle *, Emitter *, int);
void Particle_DrawTrail(Particle *, Emitter *, int);

void Particle_Draw(Particle *o, Emitter *x, int a)
{
    if (o->flags & 8) {
        switch (x->kind) {
        case 0:
            Particle_DrawQuad(o, x, a);
            break;
        case 1:
            Particle_DrawPoint(o, x, a);
            break;
        case 2:
            Particle_DrawModel(o, x, a);
            break;
        case 5:
            Particle_DrawTrail(o, x, a);
            break;
        case 3:
        case 4:
        case 6:
        case 7:
            break;
        }
    }
    o->flags &= ~0x10;
}
}
