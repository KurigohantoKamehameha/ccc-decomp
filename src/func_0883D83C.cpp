/* 0x0883D83C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x39C]; int v; };
extern "C" int func_0883D83C(S* s){ return s->v; }
