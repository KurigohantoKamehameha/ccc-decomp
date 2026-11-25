/* 0x0880B59C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x9F8]; int v; };
extern "C" int func_0880B59C(S* s){ return s->v; }
