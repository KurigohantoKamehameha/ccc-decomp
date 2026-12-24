#include "game/gfx_light.h"

extern "C" void sceGuLightColor(int, int, int);
extern "C" void sceGuLight(int, int, int, int *);

extern "C" void Gfx_SetLight(GfxLight *s)
{
    sceGuLightColor(s->index, 1, s->color);
    sceGuLightColor(s->index, 2, s->color);
    sceGuLightColor(s->index, 4, s->color);
    sceGuLight(s->index, s->type, s->components, ((int *)&s->x));
}
