#include "game/emitter.h"

extern "C" {
typedef struct O O;
void Particle_DrawBurst(O *, Emitter *, int);
void Particle_DrawKind6(O *, Emitter *, int);
void Particle_DrawBlur(O *, Emitter *, int);
void Particle_DrawKind9(O *, Emitter *, int);

void Particle_DrawScreen(O *o, Emitter *x, int a)
{
    switch (x->kind) {
    case 4:
        Particle_DrawBurst(o, x, a);
        break;
    case 6:
        Particle_DrawKind6(o, x, a);
        break;
    case 8:
        Particle_DrawBlur(o, x, a);
        break;
    case 9:
        Particle_DrawKind9(o, x, a);
        break;
    }
}
}
