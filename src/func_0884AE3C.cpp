/* 0x0884AE3C — matches SNC 1.2.7503.0 -O2 CPP. */
struct X { unsigned flags; char pad[0x1E0 - 4]; int f1E0; };
struct E { unsigned flags; char p4[0xC]; X x; char pad[0x6C0 - 0x10 - sizeof(X)]; };
struct S { E *e; int n; };
extern "C" void func_0884AE3C(S *s, int v){ if (s->n) { for (int i = 0; i < 5; i++) { E *e = &s->e[i]; if (e->flags & 1) { X *x = &e->x; x->f1E0 = v; x->flags |= 0x80; } } } }
