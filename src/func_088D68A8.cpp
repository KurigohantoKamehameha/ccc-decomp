/* 0x088D68A8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x2CF8]; unsigned char v; };
extern "C" void func_088D68A8(S* s){ s->v = 0; }
