#include "game/effect_pack.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_globals.h"
#include "game/effect_texture_funcs.h"
#include "game/libc_funcs.h"
#include "game/psp_funcs.h"
#include "game/slot_funcs.h"

int EffectPack_IsMagicValid(void *arg0)
{
    signed char temp_a0;

    if (((*(signed char *)((char *)arg0 + 0)) == 0x45) && ((*(signed char *)((char *)arg0 + 1)) == 0x46) &&
        ((temp_a0 = (*(signed char *)((char *)arg0 + 2)), (temp_a0 == 0x43)) || (temp_a0 == 0x50))) {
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

int EffectPack_IsValid(int p0, Chunk *p1)
{
    if (((S1 *)p1) == 0) {
        return 0;
    }
    int r0 = EffectPack_IsMagicValid((S1 *)p1);
    if (r0 == 0) {
        return 0;
    }
    if (((S1 *)p1)->version != 0x64) {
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
    return;
}

struct FindEffectView {
    const char *name;
    int val;
};

int EffectPack_FindEffect(EffectPack *effectPack, const char *s)
{
    int n = effectPack->effectCount;
    int len = strlen(s);
    if (!effectPack->id || !n || !s)
        return 0;
    for (int i = 0; i < n; i++) {
        const char *nm = ((FindEffectView *)effectPack->effects)[i].name;
        if (nm && strncasecmp(s, nm, len) == 0)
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

void EffectPack_PrepareModels(EffectPack *effectPack)
{
    unsigned char bVar1;
    void *p0;
    int iVar2;
    int new_var;
    if (((int)effectPack) != 0) {
        bVar1 = *((unsigned char *)(((int)effectPack) + 0x20));
        new_var = (new_var < ((int)((unsigned int)bVar1))) * 0;
        new_var = new_var;
        iVar2 = new_var;
        if (new_var < bVar1) {
            do {
                p0 = *((void **)((*((int *)(((int)effectPack) + 0x10))) + iVar2));
                if (p0 != (void *)0x0) {
                    EffectModel_Prepare((EffectModel *)p0);
                }
                new_var = new_var + 1;
                iVar2 = iVar2 + 4;
            } while (new_var < ((int)((unsigned int)bVar1)));
        }
    }
    return;
}
