/* 0x088740D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x120]; unsigned char v; };
extern "C" void func_088740D8(S* s, unsigned char x){ s->v = x; }
