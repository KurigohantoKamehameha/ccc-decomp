/* 0x08954C44 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xD4]; int v; };
extern "C" void func_08954C44(S* s){ s->v = 1; }
