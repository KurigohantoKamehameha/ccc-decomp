/* 0x0888D6D0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct M { int x; };
struct S { char pad[0x50]; M m50; char p54[0xB0 - 0x54]; M mB0; char pB4[0xD0 - 0xB4]; unsigned char bD0; };
extern "C" void func_089A198C(M *, S *); extern "C" int func_089A1AF8(M *, const char *); extern "C" char D_089B7D20[1];
extern "C" void func_088B8F00(M *); extern "C" void func_0888D6A0(void);
extern "C" void func_0888D6D0(S *s){ M *m = &s->mB0; func_089A198C(m, s); if (func_089A1AF8(m, D_089B7D20)) func_088B8F00(&s->m50); if (s->bD0 == 1) func_0888D6A0(); }
