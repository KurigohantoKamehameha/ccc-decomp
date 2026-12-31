#include "game/ref.h"
#include "game/addr.h"
#include "game/effect_pack.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_globals.h"
#include "game/effect_texture_funcs.h"
#include "game/libc_funcs.h"
#include "game/psp_funcs.h"
#include "game/slot_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/gu.h"

extern "C" {
extern char D_08A1FA28[];
}

int EffectPack_IsMagicValid(void *data)
{
    signed char *magic = (signed char *)data;
    signed char thirdChar;

    if (magic[0] == 'E' && magic[1] == 'F' && ((thirdChar = magic[2]), (thirdChar == 'C' || thirdChar == 'P'))) {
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

int EffectPack_IsValid(Addr p0, Chunk *chunk)
{
    if (!chunk) {
        return 0;
    }
    int magicValid = EffectPack_IsMagicValid(chunk);
    if (magicValid == 0) {
        return 0;
    }
    if (((EffectPackHeader *)chunk)->version != 0x64) {
        return 0;
    }
    return 1;
}

void EffectPack_Release(EffectPack *effectPack)
{
    int i;
    for (i = 0; i < effectPack->effectCount; i++)
        EffectHeap_Free(&effectPack->effects[i]);
    effectPack->effects = 0;
    for (i = effectPack->textureCount - 1; i >= 0; i--) {
        EffectTexture_Delete((Addr)effectPack->textures[i]);
        effectPack->textures[i] = 0;
    }
    EffectHeap_Free(effectPack->textures);
    effectPack->textures = 0;
    for (i = effectPack->modelCount - 1; i >= 0; i--) {
        EffectModel_Delete(effectPack->models[i]);
        effectPack->models[i] = 0;
    }
    EffectHeap_Free(effectPack->models);
    effectPack->models = 0;
    EffectPack_Clear(effectPack);
    Slot_StopById((Addr)effectPack);
}

void EffectPack_ReleaseIfUnused(EffectPack *effectPack)
{
    if ((effectPack->flags & EFFECT_PACK_FREED_WHEN_UNUSED) == 0) {
        return;
    }
    if (effectPack->refCount > 0) {
        return;
    }
    EffectPack_Release(effectPack);
}

Addr EffectPack_FindEffect(EffectPack *effectPack, const char *name)
{
    int count = effectPack->effectCount;
    int len = strlen(name);
    if (!effectPack->id || !count || !name)
        return 0;
    for (int i = 0; i < count; i++) {
        const char *entryName = effectPack->effects[i].name;
        if (entryName && strncasecmp(name, entryName, len) == 0)
            return (Addr)effectPack->effects[i].data;
    }
    return 0;
}

typedef struct TextureBindCache {
    REF(EffectPack) pack;
    int id;
    int wrap;
} TextureBindCache;

void EffectPack_BindTexture(EffectPack *effectPack, int id, int unused, Addr wrap)
{
    int i;
    TextureBindCache *cache;
    if (effectPack == 0)
        return;
    cache = (TextureBindCache *)&g_TextureBindCache;
    if (cache->pack == effectPack && cache->id == id && cache->wrap == wrap)
        return;
    for (i = 0; i < effectPack->textureCount; i++) {
        if (EffectTexture_GetId(effectPack->textures[i]) == id) {
            sceGuTexFunc(GU_MODULATE, GU_RGBA);
            sceGuTexMapMode(0, 0, 0);
            sceGuTexWrap(wrap, wrap);
            sceGuTexFilter(GU_LINEAR, GU_LINEAR);
            sceGuMaterial(1, -1);
            EffectTexture_Bind(effectPack->textures[i], id);
            cache->pack = effectPack;
            cache->id = id;
            cache->wrap = wrap;
            break;
        }
    }
}

void EffectPack_PrepareModels(EffectPack *effectPack)
{
    unsigned char count;
    EffectModel *model;
    int index;
    if (effectPack) {
        count = effectPack->modelCount;
        for (index = 0; index < count; index++) {
            model = effectPack->models[index];
            if (model) {
                EffectModel_Prepare(model);
            }
        }
    }
}

UAddr EffectPack_CloneModel(Addr effectPackArg, int index)
{
    EffectPack *effectPack = (EffectPack *)effectPackArg;
    if (!effectPack->models || !effectPack->models[index])
        return 0;
    return (UAddr)EffectModel_Clone(effectPack->models[index]);
}

static inline EffectPackChunk *NextChunk(EffectPackChunk *node)
{
    return (EffectPackChunk *)((char *)node + node->size);
}

static inline char *Ext(EffectPackChunk *chunk)
{
    int i;
    for (i = strlen(chunk->name); i >= 0; i--)
        if (chunk->name[i] == '.')
            break;
    return &chunk->name[i];
}

static inline void AddData(EffectModel *model, EffectPackChunk *chunk, int tagged)
{
    char *ext = Ext(chunk);
    if (strcasecmp(ext, ".IMM") == 0 || strcasecmp(ext, ".ANM") == 0)
        EffectModel_AddMotion(model, chunk->data, chunk->size - 0x20, 0);
    else if (strcasecmp(ext, ".IMTA") == 0)
        EffectModel_AddTexAnim(model, (Addr)chunk->data, chunk->size - 0x20, 0, tagged);
}

static inline EffectPackChunk *AddAll(EffectPack *pack, EffectModel *model, EffectPackChunk *node, int tagged)
{
    if (!node)
        return node;
    while (node->type == EFFECT_CHUNK_MOTION) {
        AddData(model, node, tagged);
        node = NextChunk(node);
    }
    pack->modelCount++;
    return node;
}

int EffectPack_Load(EffectPack *effectPack, void *data, unsigned int b1, unsigned int isBattle, int tagged)
{
    int index = 0;
    EffectPackChunk *chunk = (EffectPackChunk *)data;
    int type;
    if (effectPack && data) {
        if (EffectPack_IsValid((Addr)effectPack, (Chunk *)chunk)) {
            effectPack->name = D_08A1FA28;
            if (((EffectPackHeader *)chunk)->textureCount > 0) {
                effectPack->textures =
                    (REF(EffectTexture) *)EffectHeap_New(((EffectPackHeader *)chunk)->textureCount * 4);
                sceVfpuMemset((unsigned char *)effectPack->textures, 0, ((EffectPackHeader *)chunk)->textureCount * 4);
            }
            if (((EffectPackHeader *)chunk)->effectCount > 0) {
                effectPack->effects = (EffectPackEntry *)EffectHeap_New(((EffectPackHeader *)chunk)->effectCount * 8);
                // Original bug: an entry has 8 bytes, so only half of the array is cleared.
                sceVfpuMemset((unsigned char *)effectPack->effects, 0, ((EffectPackHeader *)chunk)->effectCount * 4);
            }
            if (((EffectPackHeader *)chunk)->modelCount > 0) {
                effectPack->models = (REF(EffectModel) *)EffectHeap_New(((EffectPackHeader *)chunk)->modelCount * 4);
                sceVfpuMemset((unsigned char *)effectPack->models, 0, ((EffectPackHeader *)chunk)->modelCount * 4);
            }
            chunk = (EffectPackChunk *)((char *)data + 0x10);
            while (type = chunk->type) {
                switch (type) {
                case EFFECT_CHUNK_EFFECT:
                    effectPack->effects[effectPack->effectCount].name = chunk->name;
                    effectPack->effects[effectPack->effectCount].data = chunk->data;
                    chunk = NextChunk(chunk);
                    effectPack->effectCount++;
                    break;
                case EFFECT_CHUNK_TEXTURE:
                    effectPack->textures[effectPack->textureCount] = (EffectTexture *)EffectTexture_New(
                        (Addr)effectPack->textures[effectPack->textureCount], index, (Texture *)chunk->data);
                    index++;
                    effectPack->textureCount++;
                    chunk = NextChunk(chunk);
                    break;
                case EFFECT_CHUNK_MODEL: {
                    EffectModel *obj = 0;
                    obj = EffectModel_New(obj, chunk->data, chunk->size - 0x20, tagged);
                    effectPack->models[effectPack->modelCount] = obj;
                    chunk = NextChunk(chunk);
                    chunk = AddAll(effectPack, obj, chunk, tagged);
                    break;
                }
                case EFFECT_CHUNK_MOTION:
                    chunk = NextChunk(chunk);
                    break;
                default:
                    chunk = NextChunk(chunk);
                    break;
                }
            }
            if (!effectPack->effectCount && !effectPack->textureCount && !effectPack->modelCount) {
                EffectPack_Release(effectPack);
                return 0;
            }
        }
        effectPack->id = (Addr)data;
        effectPack->f14 = 0;
        effectPack->flags &= ~EFFECT_PACK_FREED_WHEN_UNUSED;
        effectPack->flags = (effectPack->flags & ~2) | ((b1 & 1) << 1);
        effectPack->flags = (effectPack->flags & ~EFFECT_PACK_BATTLE) | ((isBattle & 1) << 2);
        return 1;
    }
    return 0;
}
