/* 0x089834A8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[32]; long long x; };
extern "C" long long func_089834A8(S* p){ return p->x; }
