struct Item { char pad0[0x30]; char model[0x230]; };
struct Block { char data[0x30]; };
template <class T> struct Vector { T *first, *last, *limit; };
struct Obj {
    char pad0[8];
    void *cells;
    char padC[0x104];
    char slots[0x28];
    Vector<int> f138;
    Vector<int> f144;
    Vector<Block> blocks;
    Vector<Item> items;
    Vector<int> f168;
};
extern "C" {
void BgField_Unload(Obj *);
void Field_ReleaseMapPak(Obj *);
void __vec_delete(void *, int, int, void *, int, int);
void FieldModelSlot_Dtor(void *, int);
void PaletteList_Dtor(void *, int);
void func_088FB21C(void *);
void func_088FB1C4(void *, int);
void Mem_Free(void *);
extern int D_08A2B580;
}
static inline void DestroyModel(char *m)
{
    func_088FB21C(m);
    func_088FB1C4(m, 2);
}
static inline void Destroy(Item *p)
{
    if (p) DestroyModel(p->model);
}
static inline void DestroyRange(Item *a, Item *b)
{
    Item *last = b;
    Item *p = a;
    for (; p != last; p++) Destroy(p);
}
static inline void DestroyRange(Block *a, Block *b)
{
    Block *p = a;
    for (; p != b; p++) ;
}
static inline void DestroyRange(int *, int *) {}
#define FREE_VECTOR(v) \
    if (&(v)) { \
        DestroyRange((v).first, (v).last); \
        if (&(v)) { \
            if ((v).first) Mem_Free((v).first); \
        } \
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
        D_08A2B580 = 0;
        FREE_VECTOR(o->f168);
        FREE_VECTOR(o->items);
        FREE_VECTOR(o->blocks);
        FREE_VECTOR(o->f144);
        FREE_VECTOR(o->f138);
        __vec_delete(o->slots, 5, 8, (void *)PaletteList_Dtor, 0, 0);
        if (flags & 1) Mem_Free(o);
    }
}
