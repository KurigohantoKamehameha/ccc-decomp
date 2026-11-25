/* 0x088BAA7C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x20]; int v; };
extern "C" void func_088BAA7C(S* s){ s->v = 2; }
