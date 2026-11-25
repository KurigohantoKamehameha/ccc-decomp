/* 0x088CD80C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x5E4]; unsigned char v; };
extern "C" unsigned char func_088CD80C(S* s){ return s->v; }
