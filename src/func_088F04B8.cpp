struct R { int a[5]; int f14; };
struct E16 { int id; int n; R* r; int c; };
extern "C" E16* func_088F03DC(int id);
extern "C" R* func_088F04B8(int h)
{
    int id = h >> 16; int i; E16* e;
    if (id == -1 || id < 0 || id >= 0x400) return 0;
    i = h & 0xFFFF;
    e = func_088F03DC(id);
    if (!e) return 0;
    if (i >= e->n && id != 0 && id != 1) return 0;
    if (id != 0 && id != 1 && e->r[i].f14 == 0) return 0;
    return &e->r[i];
}
