/* 0x0880B5C4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xA0C]; int v; };
extern "C" int func_0880B5C4(S* s){ return s->v; }
