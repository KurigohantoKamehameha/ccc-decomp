typedef struct Ent { signed char b[13]; unsigned char d; signed char e[2]; } Ent;
typedef struct Tbl {
    int size;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    char pad1C[0x30 - 0x1C];
    int f30;
    char pad34[0x590 - 0x34];
    Ent *cur;
    int curN;
    Ent *ents;
    int n;
    int sel;
} Tbl;
extern void *Mem_NewArray(unsigned int);
extern void *memset(void *, int, unsigned int);
Tbl *func_0891489C(Tbl *t, Ent *src, int n)
{
    int i;
    t->ents = 0;
    t->n = 0;
    t->sel = -1;
    if (n > 0 && (t->ents = Mem_NewArray(n * sizeof(Ent))) != 0) {
        t->n = n;
        for (i = 0; i < n; i++)
            t->ents[i] = src[i];
    }
    {
        int size = 0x598;
        memset(t, 0, 0x598);
        t->size = size;
    }
    t->f4 = 0;
    t->f8 = 0;
    t->fC = 0x12;
    t->f10 = 0x14;
    t->f14 = 0x13;
    t->f18 = 0x11;
    t->f30 = 1;
    t->cur = t->ents;
    t->curN = t->n;
    return t;
}
