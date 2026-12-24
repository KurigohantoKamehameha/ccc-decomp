#include "game/effect_pack.h"

extern "C" {
typedef struct P {
    int a;
    int b;
} P;

void EffectHeap_Free(void *);
void EffectTexture_Delete(void *);
void EffectModel_Delete(void *);
void EffectPack_Clear(EffectPack *);
void Slot_StopById(EffectPack *);

void EffectPack_Release(EffectPack *o)
{
    int i;
    for (i = 0; i < o->effectCount; i++)
        EffectHeap_Free(&((P *)o->effects)[i]);
    o->effects = (void *)0;
    for (i = o->textureCount - 1; i >= 0; i--) {
        EffectTexture_Delete(((void **)o->textures)[i]);
        ((void **)o->textures)[i] = 0;
    }
    EffectHeap_Free((void **)o->textures);
    o->textures = (void *)0;
    for (i = o->modelCount - 1; i >= 0; i--) {
        EffectModel_Delete(((void **)o->models)[i]);
        ((void **)o->models)[i] = 0;
    }
    EffectHeap_Free((void **)o->models);
    o->models = (void *)0;
    EffectPack_Clear(o);
    Slot_StopById(o);
}
}
