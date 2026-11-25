/* 0x089601E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x1B4]; int v; };
extern "C" void func_089601E4(S* s, int x){ s->v = x; }
