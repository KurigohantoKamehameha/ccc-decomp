/* 0x08875904 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct S { char pad[0x8EC]; char m[0x10]; int st; };
extern "C" char D_089B502C[1];
extern "C" struct PMF D_089B4F48;
extern "C" void func_0890DC54(const char *, int, int, int, int);
extern "C" void func_089A075C(void *, int);
extern "C" int func_0890DA38(void);
extern "C" void func_089A071C(void *, const struct PMF *, bool);
extern "C" void func_08875904(struct S *s){ switch (s->st) { case 0: func_0890DC54(D_089B502C, 0, -1, 0, 0); func_089A075C(s->m, 1); break; case 1: if (!func_0890DA38()) func_089A071C(s->m, &D_089B4F48, false); break; } }
