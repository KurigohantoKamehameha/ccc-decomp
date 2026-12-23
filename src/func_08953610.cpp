typedef struct Chunk { int size; unsigned char type; char pad05[3]; char name[24]; char data[1]; } Chunk;
typedef struct Head { char pad00[0xC]; unsigned char pairCount, objectCount, pad0E, itemCount; } Head;
typedef struct Pair { char *name; void *data; } Pair;
typedef struct Pack { Head *head; const char *name; Pair *pairs; void **items; void **objects; int f14; unsigned b0 : 1, b1 : 1, b2 : 1, rest : 29; short refs; unsigned char pairCount, itemCount, objectCount; } Pack;
extern "C" {
extern char D_08A1FA28[], D_08A1FA2C[], D_08A1FA34[], D_08A1FA3C[];
int func_0895319C(Pack *, Chunk *);
void *func_089479AC(int);
void sceVfpuMemset(void *, int, int);
void *func_08956C08(void *, signed char, void *);
void *func_08947B44(void *, void *, int, int);
int strlen(const char *);
int strcasecmp(const char *, const char *);
int func_08947E74(void *, void *, int, int *);
int func_08947F54(void *, void *, int, int *, int);
void func_089531F8(Pack *);

static inline Chunk *NextChunk(Chunk *node) {
    return (Chunk *)((char *)node + node->size);
}

static inline char *Ext(Chunk *node) {
    int i;
    for (i = strlen(node->name); i >= 0; i--)
        if (node->name[i] == '.') break;
    return &node->name[i];
}

static inline void AddData(void *obj, Chunk *node, int flag) {
    char *ext = Ext(node);
    if (strcasecmp(ext, D_08A1FA2C) == 0 || strcasecmp(ext, D_08A1FA34) == 0)
        func_08947E74(obj, node->data, node->size - 0x20, 0);
    else if (strcasecmp(ext, D_08A1FA3C) == 0)
        func_08947F54(obj, node->data, node->size - 0x20, 0, flag);
}

static inline Chunk *AddAll(Pack *p, void *obj, Chunk *node, int flag) {
    if (!node) return node;
    while (node->type == 3) {
        AddData(obj, node, flag);
        node = NextChunk(node);
    }
    p->objectCount++;
    return node;
}

int func_08953610(Pack *p, Head *t, unsigned int b1, unsigned int b2, int flag) {
    int index = 0;
    Chunk *node = (Chunk *)t;
    int type;
    if (p && t) {
        if (func_0895319C(p, node)) {
            p->name = D_08A1FA28;
            if (((Head *)node)->itemCount > 0) {
                p->items = (void **)func_089479AC(((Head *)node)->itemCount * 4);
                sceVfpuMemset(p->items, 0, ((Head *)node)->itemCount * 4);
            }
            if (((Head *)node)->pairCount > 0) {
                p->pairs = (Pair *)func_089479AC(((Head *)node)->pairCount * 8);
                sceVfpuMemset(p->pairs, 0, ((Head *)node)->pairCount * 4);
            }
            if (((Head *)node)->objectCount > 0) {
                p->objects = (void **)func_089479AC(((Head *)node)->objectCount * 4);
                sceVfpuMemset(p->objects, 0, ((Head *)node)->objectCount * 4);
            }
            node = (Chunk *)((char *)t + 0x10);
            while (type = node->type) {
                switch (type) {
                case 1:
                    p->pairs[p->pairCount].name = node->name;
                    p->pairs[p->pairCount].data = node->data;
                    node = NextChunk(node);
                    p->pairCount++;
                    break;
                case 4:
                    p->items[p->itemCount] = func_08956C08(p->items[p->itemCount], index, node->data);
                    index++;
                    p->itemCount++;
                    node = NextChunk(node);
                    break;
                case 2: {
                    void *obj = 0;
                    obj = func_08947B44(obj, node->data, node->size - 0x20, flag);
                    p->objects[p->objectCount] = obj;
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
            if (!p->pairCount && !p->itemCount && !p->objectCount) {
                func_089531F8(p);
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
