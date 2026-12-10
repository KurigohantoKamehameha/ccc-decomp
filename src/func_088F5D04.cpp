struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void *vt; Hp(); ~Hp(); };
struct A { int f0; int n; char *p; };
struct B { int n; char *p; };
struct H { int na; int nb; int n8; int nC; A *a; B *b; char *f18; char *f1C; char *f20; char pad24[0x30 - 0x24]; char data[1]; };
extern "C" H *File_Load(void *, int, void *, int, void *, int);
extern "C" H *func_088F5D04(void *name, int mode)
{
    Hp hp;
    H *h = File_Load(name, mode, 0, -1, 0, 0);
    char *p;
    int i;
    if (h == 0)
        return 0;
    p = h->data;
    h->f1C = p;
    p += h->nC * 16;
    h->f20 = p;
    p += h->n8 * 16;
    h->a = (A *)p;
    p += h->na * 12;
    h->b = (B *)p;
    p += h->nb * 8;
    for (i = 0; i < h->na; i++) {
        h->a[i].p = p;
        p += h->a[i].n * 4;
    }
    for (i = 0; i < h->nb; i++) {
        h->b[i].p = p;
        p += h->b[i].n * 4;
    }
    h->f18 = p;
    return h;
}
