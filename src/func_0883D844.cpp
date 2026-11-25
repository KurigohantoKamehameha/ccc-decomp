/* 0x0883D844 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x3A0]; int v; };
extern "C" int func_0883D844(S* s){ return s->v; }
