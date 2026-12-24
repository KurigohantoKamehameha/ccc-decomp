typedef struct Item { int f[0x3F]; } Item;
typedef struct Mgr { Item *items; int cap; int count; int last; } Mgr;
extern Mgr g_EmitterPool;
void EmitterPool_FreeIndexStub(short);
void Elem_ClearNoFail(Item *);
void EmitterPool_FreeIndex(int i)
{
    if (i >= 0 && i < g_EmitterPool.cap) {
        EmitterPool_FreeIndexStub(i);
        g_EmitterPool.last = i;
        Elem_ClearNoFail(&g_EmitterPool.items[i]);
        if (g_EmitterPool.count > 0) g_EmitterPool.count--;
    }
}
