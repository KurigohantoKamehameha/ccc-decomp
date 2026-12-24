#include "game/emitter.h"

extern "C" {
typedef struct O O;
void Particle_DrawBurst(O *, Emitter *, int);
void Particle_DrawKind6(O *, Emitter *, int);
void Particle_DrawBlur(O *, Emitter *, int);
void Particle_DrawKind9(O *, Emitter *, int);

void Particle_DrawScreen(void *o, Emitter *x, int a)
{
    switch (x->kind) {
    case 4:
        Particle_DrawBurst((O *)o, x, a);
        break;
    case 6:
        Particle_DrawKind6((O *)o, x, a);
        break;
    case 8:
        Particle_DrawBlur((O *)o, x, a);
        break;
    case 9:
        Particle_DrawKind9((O *)o, x, a);
        break;
    }
}
}
