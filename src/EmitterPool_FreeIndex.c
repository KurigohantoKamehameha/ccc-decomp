typedef struct Item { int f[0x3F]; } Item;
typedef struct Mgr { Item *items; int cap; int count; int last; } Mgr;
extern Mgr D_08AEFEC0;
void func_089439E0(short);
void Elem_ClearNoFail(Item *);
void EmitterPool_FreeIndex(int i)
{
    if (i >= 0 && i < D_08AEFEC0.cap) {
        func_089439E0(i);
        D_08AEFEC0.last = i;
        Elem_ClearNoFail(&D_08AEFEC0.items[i]);
        if (D_08AEFEC0.count > 0) D_08AEFEC0.count--;
    }
}
