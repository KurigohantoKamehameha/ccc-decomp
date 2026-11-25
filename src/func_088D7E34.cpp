/* 0x088D7E34 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x1C4]; unsigned char v; };
extern "C" void func_088D7E34(S* s){ s->v = 1; }
