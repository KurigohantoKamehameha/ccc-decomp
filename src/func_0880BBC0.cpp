/* 0x0880BBC0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x1BD4]; float v; };
extern "C" void func_0880BBC0(S* s, float x){ s->v = x; }
