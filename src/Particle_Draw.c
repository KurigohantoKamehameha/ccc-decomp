#include "game/particle.h"

typedef struct X { char p[0xA8]; int kind; } X;

void Particle_DrawQuad(Particle *, X *, int);
void Particle_DrawPoint(Particle *, X *, int);
void Particle_DrawModel(Particle *, X *, int);
void Particle_DrawTrail(Particle *, X *, int);
void Particle_Draw(Particle *o, X *x, int a)
{
    if (o->flags & 8) {
        switch (x->kind) {
        case 0: Particle_DrawQuad(o, x, a); break;
        case 1: Particle_DrawPoint(o, x, a); break;
        case 2: Particle_DrawModel(o, x, a); break;
        case 5: Particle_DrawTrail(o, x, a); break;
        case 3: case 4: case 6: case 7: break;
        }
    }
    o->flags &= ~0x10;
}
