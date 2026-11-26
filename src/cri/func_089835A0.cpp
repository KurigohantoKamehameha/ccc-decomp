/* 0x089835A0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[80]; long long x; };
extern "C" long long func_089835A0(S* p){ return p->x; }
