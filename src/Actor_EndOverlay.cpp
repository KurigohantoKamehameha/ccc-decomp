#include "game/actor_funcs.h"

extern "C" {
void sceGuFog(float, float, unsigned int);
void sceGuDisable(int);
void Model_SetFog(void *, float, float, unsigned int);
void Model_ClearFlags(void *, int);

void Actor_EndOverlay(Actor *actor)
{
    float n = 0.0f, f = 1000.0f;
    unsigned int c = 0xFFFFFF;
    if (actor->overlayState > 0) {
        sceGuFog(n, f, c);
        sceGuDisable(7);
        Model_SetFog(&actor->model, n, f, c);
        Model_ClearFlags(&actor->model, 0x10000);
    }
}
}
