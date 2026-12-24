#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_texture_funcs.h"
#include "game/psp_funcs.h"
#include "game/effect_pack_globals.h"

extern "C" {
typedef struct C {
    EffectPack *t;
    int id;
    int wrap;
} C;

void EffectPack_BindTexture(EffectPack *effectPack, int id, int unused, int wrap)
{
    int i;
    C *c;
    if (effectPack == 0)
        return;
    c = (C *)&D_08AF0C9C;
    if (c->t == effectPack && c->id == id && c->wrap == wrap)
        return;
    for (i = 0; i < effectPack->textureCount; i++) {
        if (EffectTexture_GetId((EffectTexture *)(((void **)effectPack->textures)[i])) == id) {
            sceGuTexFunc(0, 1);
            sceGuTexMapMode(0, 0, 0);
            sceGuTexWrap(wrap, wrap);
            sceGuTexFilter(1, 1);
            sceGuMaterial(1, -1);
            EffectTexture_Bind((EffectTexture *)(((void **)effectPack->textures)[i]), id);
            c->t = effectPack;
            c->id = id;
            c->wrap = wrap;
            break;
        }
    }
}
}
