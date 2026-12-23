typedef struct Item { int f[19]; } Item;
typedef struct Mgr { Item *items; int cap; int count; int last; } Mgr;
extern Mgr g_EffectTrackPool;
#ifdef __cplusplus
extern "C" {
#endif
void func_08955060_Fail(Item *);
void EffectTrackPool_FreeIndex(int i)
{

    if (i >= 0 && i < g_EffectTrackPool.cap) {
        g_EffectTrackPool.last = i; func_08955060_Fail(&g_EffectTrackPool.items[i]);
        if (g_EffectTrackPool.count > 0) g_EffectTrackPool.count--;
    }
}
#ifdef __cplusplus
}
#endif
