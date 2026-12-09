struct C { char p[0x14]; unsigned int f14; };
struct B { char p[8]; struct C *f8; };
struct A { char p[0x14]; struct B *f14; };
struct E { int f0; int f4; float f8; float fC; int f10; int f14; int f18; char f1C[0x60]; };
struct A *func_088F04B8(int); struct E *func_088E73C4(int); void func_088E7448(struct E *, int, int); void *memcpy(void *, const void *, unsigned int); void func_088E8BA0(void *, int);
int func_088E890C(float x, float y, void *src, int a, int b, int id, int c, int d){ struct A *o = func_088F04B8(id); struct E *e; if (!o || !(o->f14->f8->f14 & 1)) return 0; e = func_088E73C4(0x80); if (!e) return 0; func_088E7448(e, c, d); e->f0 = 0xB; memcpy(e->f1C, src, 0x60); e->f8 = x; e->fC = y; e->f18 = a; e->f10 = b; e->f14 = id; func_088E8BA0(e->f1C, e->f10); return 1; }
