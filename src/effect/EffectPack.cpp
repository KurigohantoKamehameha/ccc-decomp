#include "game/effect_pack.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_globals.h"
#include "game/effect_texture_funcs.h"
#include "game/libc_funcs.h"
#include "game/psp_funcs.h"
#include "game/slot_funcs.h"

int EffectPack_IsMagicValid(void *data)
{
    signed char thirdChar;

    if (((*(signed char *)((char *)data + 0)) == 0x45) && ((*(signed char *)((char *)data + 1)) == 0x46) &&
        ((thirdChar = (*(signed char *)((char *)data + 2)), (thirdChar == 0x43)) || (thirdChar == 0x50))) {
        return 1;
    }
    return 0;
}

void EffectPack_Clear(EffectPack *effectPack)
{
    effectPack->id = 0;
    effectPack->name = 0;
    effectPack->effects = 0;
    effectPack->textures = 0;
    effectPack->models = 0;
    effectPack->f14 = 0;
    effectPack->refCount = 0;
    effectPack->effectCount = 0;
    effectPack->textureCount = 0;
    effectPack->modelCount = 0;
    EffectTexture_ClearCurrent();
}

struct S1;

struct S1 {
    char pad0[0x4];
    unsigned short version;
};

int EffectPack_IsValid(int p0, Chunk *chunk)
{
    if (((S1 *)chunk) == 0) {
        return 0;
    }
    int magicValid = EffectPack_IsMagicValid((S1 *)chunk);
    if (magicValid == 0) {
        return 0;
    }
    if (((S1 *)chunk)->version != 0x64) {
        return 0;
    }
    return 0x1;
}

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

void EffectPack_ReleaseIfUnused(EffectPack *effectPack)
{
    if ((effectPack->flags & 0x1) == 0) {
        return;
    }
    if (effectPack->refCount > 0) {
        return;
    }
    EffectPack_Release(effectPack);
}

struct FindEffectView {
    const char *name;
    int val;
};

int EffectPack_FindEffect(EffectPack *effectPack, const char *name)
{
    int count = effectPack->effectCount;
    int len = strlen(name);
    if (!effectPack->id || !count || !name)
        return 0;
    for (int i = 0; i < count; i++) {
        const char *entryName = ((FindEffectView *)effectPack->effects)[i].name;
        if (entryName && strncasecmp(name, entryName, len) == 0)
            return ((FindEffectView *)effectPack->effects)[i].val;
    }
    return 0;
}

typedef struct C {
    EffectPack *t;
    int id;
    int wrap;
} C;

void EffectPack_BindTexture(EffectPack *effectPack, int id, int unused, int wrap)
{
    int i;
    C *cache;
    if (effectPack == 0)
        return;
    cache = (C *)&D_08AF0C9C;
    if (cache->t == effectPack && cache->id == id && cache->wrap == wrap)
        return;
    for (i = 0; i < effectPack->textureCount; i++) {
        if (EffectTexture_GetId((EffectTexture *)(((void **)effectPack->textures)[i])) == id) {
            sceGuTexFunc(0, 1);
            sceGuTexMapMode(0, 0, 0);
            sceGuTexWrap(wrap, wrap);
            sceGuTexFilter(1, 1);
            sceGuMaterial(1, -1);
            EffectTexture_Bind((EffectTexture *)(((void **)effectPack->textures)[i]), id);
            cache->t = effectPack;
            cache->id = id;
            cache->wrap = wrap;
            break;
        }
    }
}

void EffectPack_PrepareModels(EffectPack *effectPack)
{
    unsigned char count;
    void *model;
    int offset;
    int index;
    if (((int)effectPack) != 0) {
        count = *((unsigned char *)(((int)effectPack) + 0x20));
        index = (index < ((int)((unsigned int)count))) * 0;
        index = index;
        offset = index;
        if (index < count) {
            do {
                model = *((void **)((*((int *)(((int)effectPack) + 0x10))) + offset));
                if (model != (void *)0x0) {
                    EffectModel_Prepare((EffectModel *)model);
                }
                index = index + 1;
                offset = offset + 4;
            } while (index < ((int)((unsigned int)count)));
        }
    }
}
