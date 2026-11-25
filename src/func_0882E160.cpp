/* 0x0882E160 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x540]; float v; };
extern "C" float func_0882E160(S* s){ return s->v; }
