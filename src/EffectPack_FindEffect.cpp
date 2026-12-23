struct P { const char *name; int val; };
struct E { int key; int f4; P *tab; char p[0x12]; unsigned char n; };
extern "C" int strlen(const char *);
extern "C" int strncasecmp(const char *, const char *, int);
extern "C" int EffectPack_FindEffect(E *e, const char *s)
{
    int n = e->n;
    int len = strlen(s);
    if (!e->key || !n || !s) return 0;
    for (int i = 0; i < n; i++) {
        const char *nm = e->tab[i].name;
        if (nm && strncasecmp(s, nm, len) == 0) return e->tab[i].val;
    }
    return 0;
}
