/* 0x0882D318 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x4DC]; unsigned char v; };
extern "C" unsigned char func_0882D318(S* s){ return s->v; }
