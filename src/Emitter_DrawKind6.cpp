#include "game/effect_screen_funcs.h"

extern "C" int Emitter_DrawScreenParticles(int, int);

extern "C" int Emitter_DrawKind6(int p0, int p1)
{
    EffectScreen_UseDrawBuffer();
    int r1 = Emitter_DrawScreenParticles(p0, p1);
    return r1;
}
