/* 0x088504DC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x43C]; unsigned char v; };
extern "C" unsigned char func_088504DC(S* s){ return s->v; }
