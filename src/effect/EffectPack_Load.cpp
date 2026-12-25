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

static inline char *Ext(Chunk *node)
{
    int i;
    for (i = strlen(node->name); i >= 0; i--)
        if (node->name[i] == '.')
            break;
    return &node->name[i];
}

static inline void AddData(void *obj, Chunk *node, int flag)
{
    char *ext = Ext(node);
    if (strcasecmp(ext, D_08A1FA2C) == 0 || strcasecmp(ext, D_08A1FA34) == 0)
        EffectModel_AddMotion(obj, node->data, node->size - 0x20, 0);
    else if (strcasecmp(ext, D_08A1FA3C) == 0)
        EffectModel_AddTexAnim(obj, node->data, node->size - 0x20, 0, flag);
}

static inline Chunk *AddAll(Pack *pack, void *obj, Chunk *node, int flag)
{
    if (!node)
        return node;
    while (node->type == 3) {
        AddData(obj, node, flag);
        node = NextChunk(node);
    }
    pack->modelCount++;
    return node;
}

int EffectPack_Load(EffectPack *effectPack, void *t, unsigned int b1, unsigned int b2, int flag)
{
    int index = 0;
    Chunk *node = (Chunk *)((Head *)t);
    int type;
    if (((Pack *)effectPack) && (Head *)t) {
        if (EffectPack_IsValid((int)((Pack *)effectPack), node)) {
            ((Pack *)effectPack)->name = D_08A1FA28;
            if (((Head *)node)->textureCount > 0) {
                ((Pack *)effectPack)->textures = (void **)EffectHeap_New(((Head *)node)->textureCount * 4);
                sceVfpuMemset((unsigned char *)(((Pack *)effectPack)->textures), 0, ((Head *)node)->textureCount * 4);
            }
            if (((Head *)node)->effectCount > 0) {
                ((Pack *)effectPack)->effects = (Pair *)EffectHeap_New(((Head *)node)->effectCount * 8);
                sceVfpuMemset((unsigned char *)(((Pack *)effectPack)->effects), 0, ((Head *)node)->effectCount * 4);
            }
            if (((Head *)node)->modelCount > 0) {
                ((Pack *)effectPack)->models = (void **)EffectHeap_New(((Head *)node)->modelCount * 4);
                sceVfpuMemset((unsigned char *)(((Pack *)effectPack)->models), 0, ((Head *)node)->modelCount * 4);
            }
            node = (Chunk *)((char *)((Head *)t) + 0x10);
            while (type = node->type) {
                switch (type) {
                case 1:
                    ((Pack *)effectPack)->effects[((Pack *)effectPack)->effectCount].name = node->name;
                    ((Pack *)effectPack)->effects[((Pack *)effectPack)->effectCount].data = node->data;
                    node = NextChunk(node);
                    ((Pack *)effectPack)->effectCount++;
                    break;
                case 4:
                    ((Pack *)effectPack)->textures[((Pack *)effectPack)->textureCount] =
                        EffectTexture_New((int)(((Pack *)effectPack)->textures[((Pack *)effectPack)->textureCount]),
                            index, (Texture *)node->data);
                    index++;
                    ((Pack *)effectPack)->textureCount++;
                    node = NextChunk(node);
                    break;
                case 2: {
                    void *obj = 0;
                    obj = EffectModel_New(obj, node->data, node->size - 0x20, flag);
                    ((Pack *)effectPack)->models[((Pack *)effectPack)->modelCount] = obj;
                    node = NextChunk(node);
                    node = AddAll((Pack *)effectPack, obj, node, flag);
                    break;
                }
                case 3:
                    node = NextChunk(node);
                    break;
                default:
                    node = NextChunk(node);
                    break;
                }
            }
            if (!((Pack *)effectPack)->effectCount && !((Pack *)effectPack)->textureCount &&
                !((Pack *)effectPack)->modelCount) {
                EffectPack_Release((EffectPack *)((Pack *)effectPack));
                return 0;
            }
        }
        ((Pack *)effectPack)->head = (Head *)t;
        ((Pack *)effectPack)->f14 = 0;
        ((Pack *)effectPack)->b0 = 0;
        ((Pack *)effectPack)->b1 = b1;
        ((Pack *)effectPack)->b2 = b2;
        return 1;
    }
    return 0;
}
}
