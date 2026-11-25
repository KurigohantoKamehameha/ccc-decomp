/* 0x0883D84C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x39C]; int v; };
extern "C" void func_0883D84C(S* s, int x){ s->v = x; }
