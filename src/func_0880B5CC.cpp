/* 0x0880B5CC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xA10]; int v; };
extern "C" int func_0880B5CC(S* s){ return s->v; }
