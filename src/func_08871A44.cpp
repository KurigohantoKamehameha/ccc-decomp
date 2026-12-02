/* 0x08871A44 — matches SNC 1.2.7503.0 -O2 CPP. */
struct M { int x; };
struct C { unsigned char st; };
struct S { char pad[0x50]; M m50; char p54[0xB0 - 0x54]; M mB0; char pB4[0xC4 - 0xB4]; C c; };
extern "C" void func_089A00F0(M *, S *); extern "C" int func_089A029C(M *, const char *); extern "C" char D_089B2BC0[1];
extern "C" void func_088B8F00(M *); extern "C" void func_08871A04(void);
extern "C" void func_08871A44(S *s){ M *m = &s->mB0; func_089A00F0(m, s); if (func_089A029C(m, D_089B2BC0) != 0) { func_088B8F00(&s->m50); } C *c = &s->c; if (c->st == 1) func_08871A04(); }
