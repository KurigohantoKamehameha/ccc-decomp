/* 0x0896C158 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x48]; int v; };
extern "C" void func_0896C158(S* s){ s->v = 10; }
