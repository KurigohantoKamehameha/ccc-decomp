/* 0x0894577C — matches SNC 1.2.7503.0 -O2 CPP. */
struct V { int pad[2]; float v[3]; };
struct K { char pad[3]; char flags; int pad4; V a; char padx[0x1C - 8 - sizeof(V)]; V b; };
struct E { int pad[2]; V v; };
extern "C" void func_08998858(void *, void *, void *, float);
extern "C" void func_08944400(void *, void *, unsigned char, E **, E **, E **, E **);
extern "C" void func_0899889C(void *, void *, void *, void *, void *, float);
extern "C" void func_0894577C(void *p, void *o, void *q, unsigned char m, K *c, float f){ int k = c->flags & 0x10; if (k == 0) { func_08998858(o, &c->a, &c->b, f); } else if (k == 0x10) { E *e0, *e1, *e2, *e3; func_08944400(p, q, m, &e0, &e1, &e2, &e3); func_0899889C(o, &e0->v, &e1->v, &e2->v, &e3->v, f); } }

