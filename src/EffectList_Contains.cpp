struct E {
    int a, b, c;
    char pad[0x170 - 12];
};

struct G {
    E *tab;
    int n;
};

static inline int Full(E *e)
{
    return e->a && e->b && e->c;
}

static inline int Ok(E *e)
{
    int r = 0;
    if (e)
        r = Full(e);
    return r;
}

extern "C" int EffectList_Contains(G *g, E *p)
{
    int i;
    if (g->tab) {
        for (i = 0; i < g->n; i++) {
            if (&g->tab[i] == p && Ok(&g->tab[i]))
                return 1;
        }
    }
    return 0;
}
