/* 0x08983594 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char pad[72]; long long x; };
extern "C" long long func_08983594(S* p){ return p->x; }
