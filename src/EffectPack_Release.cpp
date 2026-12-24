#include "game/effect_pack.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_texture_funcs.h"
#include "game/slot_funcs.h"

extern "C" {
typedef struct P {
    int a;
    int b;
} P;

void EffectPack_Release(EffectPack *effectPack)
{
    int i;
    for (i = 0; i < effectPack->effectCount; i++)
        EffectHeap_Free(&((P *)effectPack->effects)[i]);
    effectPack->effects = (void *)0;
    for (i = effectPack->textureCount - 1; i >= 0; i--) {
        EffectTexture_Delete((int)(((void **)effectPack->textures)[i]));
        ((void **)effectPack->textures)[i] = 0;
    }
    EffectHeap_Free((void **)effectPack->textures);
    effectPack->textures = (void *)0;
    for (i = effectPack->modelCount - 1; i >= 0; i--) {
        EffectModel_Delete((EffectModel *)(((void **)effectPack->models)[i]));
        ((void **)effectPack->models)[i] = 0;
    }
    EffectHeap_Free((void **)effectPack->models);
    effectPack->models = (void *)0;
    EffectPack_Clear(effectPack);
    Slot_StopById((int)effectPack);
}
}
