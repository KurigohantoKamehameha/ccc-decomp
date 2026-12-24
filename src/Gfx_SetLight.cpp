#include "game/gfx_light.h"
#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

void Gfx_SetLight(GfxLight *gfxLight)
{
    sceGuLightColor(gfxLight->index, 1, gfxLight->color);
    sceGuLightColor(gfxLight->index, 2, gfxLight->color);
    sceGuLightColor(gfxLight->index, 4, gfxLight->color);
    sceGuLight(gfxLight->index, gfxLight->type, gfxLight->components, ((int *)&gfxLight->x));
}
