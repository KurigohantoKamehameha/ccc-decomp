/* 0x0889B08C — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct S { char pad[0x14C]; char m[0x10]; int st; };
extern "C" char D_089B8FA4[1];
extern "C" struct PMF D_089B8EC0;
extern "C" void func_0890DC54(const char *, int, int, int, int);
extern "C" void func_089A2E10(void *, int);
extern "C" int func_0890DA38(void);
extern "C" void func_089A2DD0(void *, const struct PMF *, bool);
extern "C" void func_0889B08C(struct S *s){ switch (s->st) { case 0: func_0890DC54(D_089B8FA4, 0, -1, 0, 0); func_089A2E10(s->m, 1); break; case 1: if (!func_0890DA38()) func_089A2DD0(s->m, &D_089B8EC0, false); break; } }

