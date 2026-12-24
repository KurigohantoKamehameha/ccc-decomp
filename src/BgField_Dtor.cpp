#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"
#include "game/field_model_slot_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_list_funcs.h"
#include "game/bg_field_globals.h"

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
void __vec_delete(void *, int, int, void *, int, int);
}

static inline void DestroyModel(char *m)
{
    Model_Unload((Model *)m);
    Model_Dtor((Model *)m, 2);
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

void BgField_Dtor(void *o, int flags)
{
    if ((Obj *)o) {
        BgField_Unload((Obj *)o);
        Field_ReleaseMapPak((Obj *)o);
        if (((Obj *)o)->cells) {
            __vec_delete(((Obj *)o)->cells, -1, 0x6C0, (void *)FieldModelSlot_Dtor, 1, 0);
            ((Obj *)o)->cells = 0;
        }
        g_BgField = 0;
        FREE_VECTOR(((Obj *)o)->soundBanks);
        FREE_VECTOR(((Obj *)o)->items);
        FREE_VECTOR(((Obj *)o)->blocks);
        FREE_VECTOR(((Obj *)o)->frontModels);
        FREE_VECTOR(((Obj *)o)->mainModels);
        __vec_delete(((Obj *)o)->slots, 5, 8, (void *)PaletteList_Dtor, 0, 0);
        if (flags & 1)
            Mem_Free((Obj *)o);
    }
}
