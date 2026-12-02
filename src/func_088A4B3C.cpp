/* 0x088A4B3C — matches SNC 1.2.7503.0 -O2 CPP. */
struct M { int x; };
struct C4 { int x; unsigned char b4; };
struct S { char pad[0x50]; M m50; char p54[0xB0 - 0x54]; M mB0; char pB4[0xC4 - 0xB4]; C4 c; char pCC[0xE0 - 0xCC]; M mE0; };
extern "C" void func_089A37C0(M *, S *); extern "C" void func_088B8F00(M *); extern "C" void func_08874300(M *); extern "C" void func_088A4B0C(void);
extern "C" void func_088A4B3C(S *s){ func_089A37C0(&s->mB0, s); func_088B8F00(&s->m50); func_08874300(&s->mE0); C4 *c = &s->c; if (c->b4 == 1) func_088A4B0C(); }
