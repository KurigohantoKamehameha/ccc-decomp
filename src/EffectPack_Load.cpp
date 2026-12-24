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
int EffectPack_IsValid(Pack *, Chunk *);
void *EffectHeap_New(int);
void sceVfpuMemset(void *, int, int);
void *EffectTexture_New(void *, signed char, void *);
void *EffectModel_New(void *, void *, int, int);
int strlen(const char *);
int strcasecmp(const char *, const char *);
int EffectModel_AddMotion(void *, void *, int, int *);
int EffectModel_AddTexAnim(void *, void *, int, int *, int);
void EffectPack_Release(Pack *);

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

static inline Chunk *AddAll(Pack *p, void *obj, Chunk *node, int flag)
{
    if (!node)
        return node;
    while (node->type == 3) {
        AddData(obj, node, flag);
        node = NextChunk(node);
    }
    p->modelCount++;
    return node;
}

int EffectPack_Load(Pack *p, Head *t, unsigned int b1, unsigned int b2, int flag)
{
    int index = 0;
    Chunk *node = (Chunk *)t;
    int type;
    if (p && t) {
        if (EffectPack_IsValid(p, node)) {
            p->name = D_08A1FA28;
            if (((Head *)node)->textureCount > 0) {
                p->textures = (void **)EffectHeap_New(((Head *)node)->textureCount * 4);
                sceVfpuMemset(p->textures, 0, ((Head *)node)->textureCount * 4);
            }
            if (((Head *)node)->effectCount > 0) {
                p->effects = (Pair *)EffectHeap_New(((Head *)node)->effectCount * 8);
                sceVfpuMemset(p->effects, 0, ((Head *)node)->effectCount * 4);
            }
            if (((Head *)node)->modelCount > 0) {
                p->models = (void **)EffectHeap_New(((Head *)node)->modelCount * 4);
                sceVfpuMemset(p->models, 0, ((Head *)node)->modelCount * 4);
            }
            node = (Chunk *)((char *)t + 0x10);
            while (type = node->type) {
                switch (type) {
                case 1:
                    p->effects[p->effectCount].name = node->name;
                    p->effects[p->effectCount].data = node->data;
                    node = NextChunk(node);
                    p->effectCount++;
                    break;
                case 4:
                    p->textures[p->textureCount] = EffectTexture_New(p->textures[p->textureCount], index, node->data);
                    index++;
                    p->textureCount++;
                    node = NextChunk(node);
                    break;
                case 2: {
                    void *obj = 0;
                    obj = EffectModel_New(obj, node->data, node->size - 0x20, flag);
                    p->models[p->modelCount] = obj;
                    node = NextChunk(node);
                    node = AddAll(p, obj, node, flag);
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
            if (!p->effectCount && !p->textureCount && !p->modelCount) {
                EffectPack_Release(p);
                return 0;
            }
        }
        p->head = t;
        p->f14 = 0;
        p->b0 = 0;
        p->b1 = b1;
        p->b2 = b2;
        return 1;
    }
    return 0;
}
}
