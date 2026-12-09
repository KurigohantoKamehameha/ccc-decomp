extern "C" void *Mem_New(int);
inline void *operator new(unsigned n) { return Mem_New(n); }
struct W { char d[0x16C]; W(int, int, int, int); };
struct S { W *w; int v; int x; };
struct O { char p[0x2658]; S s[10]; char q[0x2CE4 - 0x2658 - 120]; int n; };
extern "C" void func_088D5A3C(W *, int);
extern "C" void func_088D6D7C(O *o, int a, int b){ if (o->n < 10) { int i, idx = 0; for (i = 0; i < 10; i++) { if (!o->s[o->n].w) break; idx++; } W *w = new W(0x10C, 0x44, 0x1C, 1); o->s[idx].w = w; func_088D5A3C(w, a); o->s[idx].v = b; o->n++; } }
