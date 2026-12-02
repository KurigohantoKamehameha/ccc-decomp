/* 0x088A3720 — matches SNC 1.2.7503.0 -O2 CPP. */
struct M { int x; };
struct S { char pad[0x50]; M m50; char p54[0x1F0 - 0x54]; M m1F0; char p1F4[0x21C - 0x1F4]; unsigned char b21C; };
extern "C" void func_089A35AC(M *, S *); extern "C" int func_089A3718(M *, const char *); extern "C" char D_089B9F18[1], D_089B9F20[1], D_089B9F28[1];
extern "C" void func_088B8F00(M *); extern "C" void func_088A36F0(void);
extern "C" void func_088A3720(S *s){ M *m = &s->m1F0; func_089A35AC(m, s); if (func_089A3718(m, D_089B9F18) || func_089A3718(m, D_089B9F20) || func_089A3718(m, D_089B9F28)) func_088B8F00(&s->m50); if (s->b21C == 1) func_088A36F0(); }
