/* 0x088946E0 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x78]; int x; };
extern "C" char D_089B8624[1];
extern "C" int func_0898C56C(char *, const char *, ...);
extern "C" void func_0890E15C(char *);
extern "C" void func_0890D4E0(char *);
extern "C" void func_088946E0(int a){ char buf[32]; func_0898C56C(buf, D_089B8624, a);  }
