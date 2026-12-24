#include "game/actor_funcs.h"

struct ColorFade : ActorFade {
    void Step()
    {
        if (state != 0 && state == 1) {
            int now = time + 1;
            time = now;
            if (now < length) {
                int steps = length * now;
                if (steps > 0) {
                    float divisor = steps;
                    cur.c.r = (int)(from.c.r + (to.c.r - from.c.r) / (float)divisor);
                    cur.c.g = (int)(from.c.g + (to.c.g - from.c.g) / (float)divisor);
                    cur.c.b = (int)(from.c.b + (to.c.b - from.c.b) / (float)divisor);
                    cur.c.a = (int)(from.c.a + (to.c.a - from.c.a) / (float)divisor);
                }
            } else {
                cur.v = to.v;
            }
        }
    }
};

struct PartFade : ColorFade {
    int part;
};

extern "C" {
void Model_SetMaterialAlpha(Model *, int, int);

void Actor_UpdatePartFades(Actor *actor)
{
    if ((PartFade *)actor->partFades) {
        for (int i = 0; i < actor->partFadeCount; i++) {
            PartFade *fade = &((PartFade *)actor->partFades)[i];
            fade->Step();
            Model_SetMaterialAlpha(&actor->model, fade->part, fade->cur.c.a);
        }
    }
}
}
