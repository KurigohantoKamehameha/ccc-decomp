typedef struct Item { int f[19]; } Item;
typedef struct Mgr { Item *items; int cap; int count; int last; } Mgr;
extern Mgr D_08AF0CA8;
#ifdef __cplusplus
extern "C" {
#endif
void func_08955060_Fail(Item *);
void EffectTrackPool_FreeIndex(int i)
{

    if (i >= 0 && i < D_08AF0CA8.cap) {
        D_08AF0CA8.last = i; func_08955060_Fail(&D_08AF0CA8.items[i]);
        if (D_08AF0CA8.count > 0) D_08AF0CA8.count--;
    }
}
#ifdef __cplusplus
}
#endif
