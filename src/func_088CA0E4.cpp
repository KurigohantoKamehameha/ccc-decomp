/* 0x088CA0E4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct S { char pad[0x110]; char m[0x10]; int st; };
extern "C" char D_089BC8C8[1];
extern "C" struct PMF D_089BC780;
extern "C" void func_0890DC54(const char *, int, int, int, int);
extern "C" void func_089A45D4(void *, int);
extern "C" int func_0890DA38(void);
extern "C" void func_089A4594(void *, const struct PMF *, bool);
extern "C" void func_088CA0E4(struct S *s){ switch (s->st) { case 0: func_0890DC54(D_089BC8C8, 0, -1, 0, 0); func_089A45D4(s->m, 1); break; case 1: if (!func_0890DA38()) func_089A4594(s->m, &D_089BC780, false); break; } }

