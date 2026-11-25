/* 0x0889CE80 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x34]; int v; };
extern "C" int func_0889CE80(S* s){ return s->v; }
