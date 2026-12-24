#include "game/effect_pack.h"

extern "C" {
typedef struct C {
    EffectPack *t;
    int id;
    int wrap;
} C;

extern C D_08AF0C9C;
signed char EffectTexture_GetId(void *);
void EffectTexture_Bind(void *, signed char);
void sceGuTexFunc(int, int);
void sceGuTexMapMode(int, int, int);
void sceGuTexWrap(int, int);
void sceGuTexFilter(int, int);
void sceGuMaterial(int, int);

void EffectPack_BindTexture(EffectPack *effectPack, int id, int unused, int wrap)
{
    int i;
    C *c;
    if (effectPack == 0)
        return;
    c = &D_08AF0C9C;
    if (c->t == effectPack && c->id == id && c->wrap == wrap)
        return;
    for (i = 0; i < effectPack->textureCount; i++) {
        if (EffectTexture_GetId(((void **)effectPack->textures)[i]) == id) {
            sceGuTexFunc(0, 1);
            sceGuTexMapMode(0, 0, 0);
            sceGuTexWrap(wrap, wrap);
            sceGuTexFilter(1, 1);
            sceGuMaterial(1, -1);
            EffectTexture_Bind(((void **)effectPack->textures)[i], id);
            c->t = effectPack;
            c->id = id;
            c->wrap = wrap;
            break;
        }
    }
}
}
