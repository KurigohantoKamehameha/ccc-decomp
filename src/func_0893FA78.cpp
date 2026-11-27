/* 0x0893FA78 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct VE { char pad[0x1C]; unsigned char f; char p[3]; };
struct V { struct VE *e; unsigned n; };
extern "C" int func_0893FA78(struct V *v){ int c = 0; for (unsigned i = 0; i < v->n; i++) if (v->e[i].f) c++; return c; }
