#include "game/actor_funcs.h"
#include "game/model_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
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
