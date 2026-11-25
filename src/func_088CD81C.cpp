/* 0x088CD81C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x5E9]; unsigned char v; };
extern "C" void func_088CD81C(S* s, unsigned char x){ s->v = x; }
