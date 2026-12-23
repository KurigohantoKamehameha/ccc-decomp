struct Entry {
    int id;
    char pad[0x20];
    int Valid() const { int r = id != 0; return r; }
    unsigned Is(int k) const { return k == id; }
};
struct List { Entry *e; int n; };
extern "C" List D_08A2B500;
extern "C" int EffectPackPool_Contains(int id)
{
    int i;
    for (i = 0; i < D_08A2B500.n; i++) {
        if (D_08A2B500.e[i].Valid() && D_08A2B500.e[i].Is(id))
            return 1;
    }
    return 0;
}
