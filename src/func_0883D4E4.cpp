/* 0x0883D4E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x3AC]; unsigned char v; };
extern "C" unsigned char func_0883D4E4(S* s){ return s->v; }
