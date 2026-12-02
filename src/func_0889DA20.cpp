/* 0x0889DA20 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct S { char pad[0x230]; char m[0x10]; int st; };
extern "C" char D_089B9968[1];
extern "C" struct PMF D_089B9210;
extern "C" void func_0890DC54(const char *, int, int, int, int);
extern "C" void func_089A30C0(void *, int);
extern "C" int func_0890DA38(void);
extern "C" void func_089A3080(void *, const struct PMF *, bool);
extern "C" void func_0889DA20(struct S *s){ switch (s->st) { case 0: func_0890DC54(D_089B9968, 0, -1, 0, 0); func_089A30C0(s->m, 1); break; case 1: if (!func_0890DA38()) func_089A3080(s->m, &D_089B9210, false); break; } }

