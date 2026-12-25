#include "game/effect_pack.h"
#include "game/effect_texture_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern char D_08A1FA28[], D_08A1FA2C[], D_08A1FA34[], D_08A1FA3C[];
void *EffectModel_New(void *, void *, int, int);
int EffectModel_AddMotion(void *, void *, int, int *);
int EffectModel_AddTexAnim(void *, void *, int, int *, int);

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

static inline void AddData(void *model, EffectPackChunk *chunk, int tagged)
{
    char *ext = Ext(chunk);
    if (strcasecmp(ext, D_08A1FA2C) == 0 || strcasecmp(ext, D_08A1FA34) == 0)
        EffectModel_AddMotion(model, chunk->data, chunk->size - 0x20, 0);
    else if (strcasecmp(ext, D_08A1FA3C) == 0)
        EffectModel_AddTexAnim(model, chunk->data, chunk->size - 0x20, 0, tagged);
}

static inline EffectPackChunk *AddAll(EffectPack *pack, void *model, EffectPackChunk *node, int tagged)
{
    if (!node)
        return node;
    while (node->type == 3) {
        AddData(model, node, tagged);
        node = NextChunk(node);
    }
    pack->modelCount++;
    return node;
}

int EffectPack_Load(EffectPack *effectPack, void *data, unsigned int b1, unsigned int b2, int tagged)
{
    int index = 0;
    EffectPackChunk *chunk = (EffectPackChunk *)data;
    int type;
    if (effectPack && data) {
        if (EffectPack_IsValid((int)effectPack, (Chunk *)chunk)) {
            effectPack->name = D_08A1FA28;
            if (((EffectPackHeader *)chunk)->textureCount > 0) {
                effectPack->textures = (EffectTexture **)EffectHeap_New(((EffectPackHeader *)chunk)->textureCount * 4);
                sceVfpuMemset((unsigned char *)effectPack->textures, 0, ((EffectPackHeader *)chunk)->textureCount * 4);
            }
            if (((EffectPackHeader *)chunk)->effectCount > 0) {
                effectPack->effects = (EffectPackEntry *)EffectHeap_New(((EffectPackHeader *)chunk)->effectCount * 8);
                sceVfpuMemset((unsigned char *)effectPack->effects, 0, ((EffectPackHeader *)chunk)->effectCount * 4);
            }
            if (((EffectPackHeader *)chunk)->modelCount > 0) {
                effectPack->models = (EffectModel **)EffectHeap_New(((EffectPackHeader *)chunk)->modelCount * 4);
                sceVfpuMemset((unsigned char *)effectPack->models, 0, ((EffectPackHeader *)chunk)->modelCount * 4);
            }
            chunk = (EffectPackChunk *)((char *)data + 0x10);
            while (type = chunk->type) {
                switch (type) {
                case 1:
                    effectPack->effects[effectPack->effectCount].name = chunk->name;
                    effectPack->effects[effectPack->effectCount].data = chunk->data;
                    chunk = NextChunk(chunk);
                    effectPack->effectCount++;
                    break;
                case 4:
                    effectPack->textures[effectPack->textureCount] = (EffectTexture *)EffectTexture_New(
                        (int)effectPack->textures[effectPack->textureCount], index, (Texture *)chunk->data);
                    index++;
                    effectPack->textureCount++;
                    chunk = NextChunk(chunk);
                    break;
                case 2: {
                    void *obj = 0;
                    obj = EffectModel_New(obj, chunk->data, chunk->size - 0x20, tagged);
                    effectPack->models[effectPack->modelCount] = (EffectModel *)obj;
                    chunk = NextChunk(chunk);
                    chunk = AddAll(effectPack, obj, chunk, tagged);
                    break;
                }
                case 3:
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
        effectPack->id = (int)data;
        effectPack->f14 = 0;
        effectPack->flags &= ~1;
        effectPack->flags = (effectPack->flags & ~2) | ((b1 & 1) << 1);
        effectPack->flags = (effectPack->flags & ~4) | ((b2 & 1) << 2);
        return 1;
    }
    return 0;
}
}
