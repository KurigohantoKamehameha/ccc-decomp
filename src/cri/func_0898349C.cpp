/* 0x0898349C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[24]; long long x; };
extern "C" long long func_0898349C(S* p){ return p->x; }
