/* 0x08894BD4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct S { char pad[0x85C]; char m[0x10]; int st; };
extern "C" char D_089B8738[1];
extern "C" struct PMF D_089B8648;
extern "C" void func_0890DC54(const char *, int, int, int, int);
extern "C" void func_089A268C(void *, int);
extern "C" int func_0890DA38(void);
extern "C" void func_089A264C(void *, const struct PMF *, bool);
extern "C" void func_08894BD4(struct S *s){ switch (s->st) { case 0: func_0890DC54(D_089B8738, 0, -1, 0, 0); func_089A268C(s->m, 1); break; case 1: if (!func_0890DA38()) func_089A264C(s->m, &D_089B8648, false); break; } }

