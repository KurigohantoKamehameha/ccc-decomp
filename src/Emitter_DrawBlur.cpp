#include "game/effect_screen_funcs.h"

extern "C" int Emitter_DrawScreenParticles(int, int);

extern "C" void Emitter_DrawBlur(int p0, int p1)
{
    EffectScreen_CopyToWork(0xFFFFFF);
    Emitter_DrawScreenParticles(p0, p1);
}
