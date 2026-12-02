/* 0x088D527C — matches SNC 1.2.7503.0 -O2 CPP. */
struct M { int x; };
struct S { char pad[0x50]; M m50; char p54[0xB0 - 0x54]; M mB0; char pB4[0xCC - 0xB4]; unsigned char bD0; };
extern "C" void func_089A4B10(M *, S *); extern "C" int func_089A4C7C(M *, const char *); extern "C" char D_089BD5C8[1];
extern "C" void func_088B8F00(M *); extern "C" void func_088D524C(void);
extern "C" void func_088D527C(S *s){ M *m = &s->mB0; func_089A4B10(m, s); if (func_089A4C7C(m, D_089BD5C8)) func_088B8F00(&s->m50); if (s->bD0 == 1) func_088D524C(); }

