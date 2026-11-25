/* 0x08918014 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x4]; int v; };
extern "C" int func_08918014(S* s){ return s->v; }
