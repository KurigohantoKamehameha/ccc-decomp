/* 0x088504D0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x43C]; unsigned char v; };
extern "C" void func_088504D0(S* s, unsigned char x){ s->v = x; }
