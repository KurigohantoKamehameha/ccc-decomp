/* 0x0883DE88 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xD]; unsigned char v; };
extern "C" void func_0883DE88(S* s, unsigned char x){ s->v = x; }
