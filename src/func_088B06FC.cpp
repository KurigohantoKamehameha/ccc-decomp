/* 0x088B06FC — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct S { char pad[0xF8C]; char m[0x10]; int st; };
extern "C" char D_089BAD94[1];
extern "C" struct PMF D_089BACE8;
extern "C" void func_0890DC54(const char *, int, int, int, int);
extern "C" void func_089A40F0(void *, int);
extern "C" int func_0890DA38(void);
extern "C" void func_089A40B0(void *, const struct PMF *, bool);
extern "C" void func_088B06FC(struct S *s){ switch (s->st) { case 0: func_0890DC54(D_089BAD94, 0, -1, 0, 0); func_089A40F0(s->m, 1); break; case 1: if (!func_0890DA38()) func_089A40B0(s->m, &D_089BACE8, false); break; } }

