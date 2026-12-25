#include "game/effect_render_funcs.h"
#include "game/psp_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned int g_EffectLastDepthTest;

void EffectRender_SetDepthTest(Particle *particle, unsigned int depthTest)
{
    if (depthTest != g_EffectLastDepthTest) {
        if (depthTest != 0) {
            sceGuDepthFunc(1);
        } else {
            sceGuDepthFunc(7);
        }
        g_EffectLastDepthTest = depthTest;
    }
}

#ifdef __cplusplus
}
#endif
