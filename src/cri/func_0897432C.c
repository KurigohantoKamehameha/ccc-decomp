/* 0x0897432C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct E { int a, b; }; struct S { char p[0x14]; int f14; }; extern int D_08AF0F74; extern char D_08A22424[1]; struct E* func_08974394(int); void func_08974094(struct E*); void func_089848EC(int, const char*);
void func_0897432C(struct S* s){ struct E* e; int id = s->f14; s->f14 = 0; e = func_08974394(id); if (e == 0) return; e->a = 0; e->b = 0; func_08974094(e); D_08AF0F74--; if (D_08AF0F74 < 0) func_089848EC(0, D_08A22424); }
