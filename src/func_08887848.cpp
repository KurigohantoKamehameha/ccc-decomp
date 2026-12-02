/* 0x08887848 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct S { char pad[0xA8C]; char m[0x10]; int st; };
extern "C" char D_089B746C[1];
extern "C" struct PMF D_089B73B8;
extern "C" void func_0890DC54(const char *, int, int, int, int);
extern "C" void func_089A15AC(void *, int);
extern "C" int func_0890DA38(void);
extern "C" void func_089A156C(void *, const struct PMF *, bool);
extern "C" void func_08887848(struct S *s){ switch (s->st) { case 0: func_0890DC54(D_089B746C, 0, -1, 0, 0); func_089A15AC(s->m, 1); break; case 1: if (!func_0890DA38()) func_089A156C(s->m, &D_089B73B8, false); break; } }

