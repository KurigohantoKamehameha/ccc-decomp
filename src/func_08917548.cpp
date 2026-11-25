/* 0x08917548 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x1C]; int v; };
extern "C" int func_08917548(S* s){ return s->v; }
