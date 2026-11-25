/* 0x0880B338 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x9B4]; int v; };
extern "C" void func_0880B338(S* s, int x){ s->v = x; }
