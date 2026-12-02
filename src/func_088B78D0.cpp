/* 0x088B78D0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct E { short x; short y; int t; };
struct L { void *f0; };
extern "C" E *func_088B8A60(L *);
extern "C" void func_088B78D0(L *l, int a, int b){ if (l->f0 && a >= 0 && b >= 0) { E *e = func_088B8A60(l); if (e) { e->x = a; e->y = b; e->t = 3; } } }

