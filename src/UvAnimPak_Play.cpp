struct E { int w[8]; int f20; };
struct T { int a; E* f4; int n8; };
struct Xo { char pad[0x14C]; float f14C; };
extern "C" void Model_SetUvAnim(Xo*, E*);
extern "C" int UvAnimPak_Play(T* t, Xo* x, int id, float f){ E* e = 0; if (t) { int i; for (i = 0; i < t->n8; i++) { E* q = &t->f4[i]; if (q->f20 == id) { e = q; break; } } } x->f14C = f; Model_SetUvAnim(x, e); return 1; }
