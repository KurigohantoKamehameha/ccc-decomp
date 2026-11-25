/* 0x08893A44 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xC4]; unsigned char v; };
extern "C" unsigned char func_08893A44(S* s){ return s->v; }
