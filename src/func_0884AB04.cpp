/* 0x0884AB04 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x78]; int x; };
extern "C" char D_089B10E4[1];
extern "C" int func_0898C56C(char *, const char *, ...);
extern "C" void func_0890E15C(char *);
extern "C" void func_0890D4E0(char *);
extern "C" void func_0884AB04(struct S *s){ char buf[256]; func_0898C56C(buf, D_089B10E4, s->x); func_0890E15C(buf); func_0890D4E0(buf); }
