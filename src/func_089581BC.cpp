/* 0x089581BC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct EE { int a; int b; int c; };
struct ES { char pad[0xE0]; struct EE *e; int x; int y; int z; };
extern "C" void func_089581BC(struct ES *s){ struct EE *e = s->e; if (e) { e->a = 0; e->c = 0; } s->y = 0; s->z = -1; }
