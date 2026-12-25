#include "game/effect_texture_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/libc_funcs.h"

typedef struct Chunk {
    int size;
    unsigned char type;
    char pad05[3];
    char name[24];
    char data[1];
} Chunk;

typedef struct Head {
    char pad00[0xC];
    unsigned char effectCount, modelCount, pad0E, textureCount;
} Head;

typedef struct Pair {
    char *name;
    void *data;
} Pair;

typedef struct Pack {
    Head *head;
    const char *name;
    Pair *effects;
    void **textures;
    void **models;
    int f14;
    unsigned b0 : 1, b1 : 1, b2 : 1, rest : 29;
    short refCount;
    unsigned char effectCount, textureCount, modelCount;
} Pack;

extern "C" {
extern char D_08A1FA28[], D_08A1FA2C[], D_08A1FA34[], D_08A1FA3C[];
void *EffectModel_New(void *, void *, int, int);
int EffectModel_AddMotion(void *, void *, int, int *);
int EffectModel_AddTexAnim(void *, void *, int, int *, int);

static inline Chunk *NextChunk(Chunk *node)
{
    return (Chunk *)((char *)node + node->size);
}

static inline char *Ext(Chunk *chunk)
{
    int i;
    for (i = strlen(chunk->name); i >= 0; i--)
        if (chunk->name[i] == '.')
            break;
    return &chunk->name[i];
}

static inline void AddData(void *model, Chunk *chunk, int tagged)
{
    char *ext = Ext(chunk);
    if (strcasecmp(ext, D_08A1FA2C) == 0 || strcasecmp(ext, D_08A1FA34) == 0)
        EffectModel_AddMotion(model, chunk->data, chunk->size - 0x20, 0);
    else if (strcasecmp(ext, D_08A1FA3C) == 0)
        EffectModel_AddTexAnim(model, chunk->data, chunk->size - 0x20, 0, tagged);
}

static inline Chunk *AddAll(Pack *pack, void *model, Chunk *node, int tagged)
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
    Chunk *chunk = (Chunk *)((Head *)data);
    int type;
    if (((Pack *)effectPack) && (Head *)data) {
        if (EffectPack_IsValid((int)((Pack *)effectPack), chunk)) {
            ((Pack *)effectPack)->name = D_08A1FA28;
            if (((Head *)chunk)->textureCount > 0) {
                ((Pack *)effectPack)->textures = (void **)EffectHeap_New(((Head *)chunk)->textureCount * 4);
                sceVfpuMemset((unsigned char *)(((Pack *)effectPack)->textures), 0, ((Head *)chunk)->textureCount * 4);
            }
            if (((Head *)chunk)->effectCount > 0) {
                ((Pack *)effectPack)->effects = (Pair *)EffectHeap_New(((Head *)chunk)->effectCount * 8);
                sceVfpuMemset((unsigned char *)(((Pack *)effectPack)->effects), 0, ((Head *)chunk)->effectCount * 4);
            }
            if (((Head *)chunk)->modelCount > 0) {
                ((Pack *)effectPack)->models = (void **)EffectHeap_New(((Head *)chunk)->modelCount * 4);
                sceVfpuMemset((unsigned char *)(((Pack *)effectPack)->models), 0, ((Head *)chunk)->modelCount * 4);
            }
            chunk = (Chunk *)((char *)((Head *)data) + 0x10);
            while (type = chunk->type) {
                switch (type) {
                case 1:
                    ((Pack *)effectPack)->effects[((Pack *)effectPack)->effectCount].name = chunk->name;
                    ((Pack *)effectPack)->effects[((Pack *)effectPack)->effectCount].data = chunk->data;
                    chunk = NextChunk(chunk);
                    ((Pack *)effectPack)->effectCount++;
                    break;
                case 4:
                    ((Pack *)effectPack)->textures[((Pack *)effectPack)->textureCount] =
                        EffectTexture_New((int)(((Pack *)effectPack)->textures[((Pack *)effectPack)->textureCount]),
                            index, (Texture *)chunk->data);
                    index++;
                    ((Pack *)effectPack)->textureCount++;
                    chunk = NextChunk(chunk);
                    break;
                case 2: {
                    void *obj = 0;
                    obj = EffectModel_New(obj, chunk->data, chunk->size - 0x20, tagged);
                    ((Pack *)effectPack)->models[((Pack *)effectPack)->modelCount] = obj;
                    chunk = NextChunk(chunk);
                    chunk = AddAll((Pack *)effectPack, obj, chunk, tagged);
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
            if (!((Pack *)effectPack)->effectCount && !((Pack *)effectPack)->textureCount &&
                !((Pack *)effectPack)->modelCount) {
                EffectPack_Release((EffectPack *)((Pack *)effectPack));
                return 0;
            }
        }
        ((Pack *)effectPack)->head = (Head *)data;
        ((Pack *)effectPack)->f14 = 0;
        ((Pack *)effectPack)->b0 = 0;
        ((Pack *)effectPack)->b1 = b1;
        ((Pack *)effectPack)->b2 = b2;
        return 1;
    }
    return 0;
}
}
