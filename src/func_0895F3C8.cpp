/* 0x0895F3C8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct BE { int v; char pad[0x6BC]; };
struct BS { int a, b; struct BE *e; };
extern "C" void func_0895F3C8(struct BS *s, int i, int v){ if (s->e) s->e[i].v = v; }
