/* 0x088F8C98 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Finds the 0x24-byte entry with id in a table, stores a float on the target and binds the entry (func_088FB5A0). */
struct E { int w[8]; int f20; };
struct T { int a; E* f4; int n8; };
struct Xo { char pad[0x14C]; float f14C; };
extern "C" void func_088FB5A0(Xo*, E*);
extern "C" int func_088F8C98(T* t, Xo* x, int id, float f){ E* e = 0; if (t) { int i; for (i = 0; i < t->n8; i++) { E* q = &t->f4[i]; if (q->f20 == id) { e = q; break; } } } x->f14C = f; func_088FB5A0(x, e); return 1; }
