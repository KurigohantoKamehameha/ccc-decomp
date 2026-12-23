struct Entry {
    int id;
    char pad[0x20];
    int Valid() const { int r = id != 0; return r; }
    unsigned Is(int k) const { return k == id; }
};
struct List { Entry *e; int n; };
extern "C" List g_EffectPackPool;
extern "C" int EffectPackPool_Contains(int id)
{
    int i;
    for (i = 0; i < g_EffectPackPool.n; i++) {
        if (g_EffectPackPool.e[i].Valid() && g_EffectPackPool.e[i].Is(id))
            return 1;
    }
    return 0;
}
