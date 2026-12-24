struct Item {
    char pad0[0x30];
    char model[0x230];
};

struct Block {
    char data[0x30];
};

template <class T> struct Vector {
    T *first, *last, *limit;
};

struct Obj {
    char pad0[8];
    void *cells;
    char padC[0x104];
    char slots[0x28];
    Vector<int> mainModels;
    Vector<int> frontModels;
    Vector<Block> blocks;
    Vector<Item> items;
    Vector<int> soundBanks;
};

extern "C" {
void BgField_Unload(Obj *);
void Field_ReleaseMapPak(Obj *);
void __vec_delete(void *, int, int, void *, int, int);
void FieldModelSlot_Dtor(void *, int);
void PaletteList_Dtor(void *, int);
void Model_Unload(void *);
void Model_Dtor(void *, int);
void Mem_Free(void *);
extern int g_BgField;
}

static inline void DestroyModel(char *m)
{
    Model_Unload(m);
    Model_Dtor(m, 2);
}

static inline void Destroy(Item *p)
{
    if (p)
        DestroyModel(p->model);
}

static inline void DestroyRange(Item *a, Item *b)
{
    Item *last = b;
    Item *p = a;
    for (; p != last; p++)
        Destroy(p);
}

static inline void DestroyRange(Block *a, Block *b)
{
    Block *p = a;
    for (; p != b; p++)
        ;
}

static inline void DestroyRange(int *, int *)
{
}

#define FREE_VECTOR(v)                                                                                                 \
    if (&(v)) {                                                                                                        \
        DestroyRange((v).first, (v).last);                                                                             \
        if (&(v)) {                                                                                                    \
            if ((v).first)                                                                                             \
                Mem_Free((v).first);                                                                                   \
        }                                                                                                              \
    }

extern "C" void BgField_Dtor(Obj *o, int flags)
{
    if (o) {
        BgField_Unload(o);
        Field_ReleaseMapPak(o);
        if (o->cells) {
            __vec_delete(o->cells, -1, 0x6C0, (void *)FieldModelSlot_Dtor, 1, 0);
            o->cells = 0;
        }
        g_BgField = 0;
        FREE_VECTOR(o->soundBanks);
        FREE_VECTOR(o->items);
        FREE_VECTOR(o->blocks);
        FREE_VECTOR(o->frontModels);
        FREE_VECTOR(o->mainModels);
        __vec_delete(o->slots, 5, 8, (void *)PaletteList_Dtor, 0, 0);
        if (flags & 1)
            Mem_Free(o);
    }
}
