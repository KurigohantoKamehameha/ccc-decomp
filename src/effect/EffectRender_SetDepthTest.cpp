#include "game/effect_render_funcs.h"
#include "game/psp_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned int D_08AF08B8;

void EffectRender_SetDepthTest(Particle *particle, unsigned int depthTest)
{
    if (depthTest != D_08AF08B8) {
        if (depthTest != 0) {
            sceGuDepthFunc(1);
        } else {
            sceGuDepthFunc(7);
        }
        D_08AF08B8 = depthTest;
    }
}

#ifdef __cplusplus
}
#endif
