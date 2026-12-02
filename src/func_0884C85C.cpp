/* 0x0884C85C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x42C]; int f42C; int f430; };
extern "C" void func_08850208(S *); extern "C" void func_088504B0(S *);
extern "C" void func_0884C85C(S *s){ if (s->f42C == 0 && s->f430 == 0) { func_08850208(s); return; } func_088504B0(s); }
