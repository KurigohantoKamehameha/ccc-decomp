#include "game/emitter.h"
#include "game/particle_funcs.h"

extern "C" {
typedef struct O O;
void Particle_DrawKind6(O *, Emitter *, int);

void Particle_DrawScreen(void *o, Emitter *x, int a)
{
    switch (x->kind) {
    case 4:
        Particle_DrawBurst((Particle *)((O *)o), x, a);
        break;
    case 6:
        Particle_DrawKind6((O *)o, x, a);
        break;
    case 8:
        Particle_DrawBlur((Particle *)((O *)o), x, a);
        break;
    case 9:
        Particle_DrawKind9((Particle *)((O *)o), x, a);
        break;
    }
}
}
