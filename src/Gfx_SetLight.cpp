#include "game/gfx_light.h"

extern "C" void sceGuLightColor(int, int, int);
extern "C" void sceGuLight(int, int, int, int *);

extern "C" void Gfx_SetLight(GfxLight *gfxLight)
{
    sceGuLightColor(gfxLight->index, 1, gfxLight->color);
    sceGuLightColor(gfxLight->index, 2, gfxLight->color);
    sceGuLightColor(gfxLight->index, 4, gfxLight->color);
    sceGuLight(gfxLight->index, gfxLight->type, gfxLight->components, ((int *)&gfxLight->x));
}
