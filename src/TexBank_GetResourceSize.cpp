struct A { int f0; int f4; int f8; int size; int p[4]; };
struct B { int f0; int size; int p[2]; };
struct Pack { int na; int nb; struct A *a; struct B *b; };
extern "C" {
int Size_Align16OrFail(int);
int TexBank_GetResourceSize(struct Pack *p) {
    if (!p) return 0;
    int n = Size_Align16OrFail(0x10);
    n += Size_Align16OrFail(p->na * 0x20);
    for (int i = 0; i < p->na; i++) n += Size_Align16OrFail(p->a[i].size);
    if (p->nb) {
        n += Size_Align16OrFail(p->nb * 0x10);
        for (int i = 0; i < p->nb; i++) n += Size_Align16OrFail(p->b[i].size);
    }
    return n;
}
}
