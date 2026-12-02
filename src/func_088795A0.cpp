/* 0x088795A0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct S { char pad[0x100]; char m[0x10]; int st; };
extern "C" char D_089B6184[1];
extern "C" struct PMF D_089B5390;
extern "C" void func_0890DC54(const char *, int, int, int, int);
extern "C" void func_089A0CD8(void *, int);
extern "C" int func_0890DA38(void);
extern "C" void func_089A0C98(void *, const struct PMF *, bool);
extern "C" void func_088795A0(struct S *s){ switch (s->st) { case 0: func_0890DC54(D_089B6184, 0, -1, 0, 0); func_089A0CD8(s->m, 1); break; case 1: if (!func_0890DA38()) func_089A0C98(s->m, &D_089B5390, false); break; } }

