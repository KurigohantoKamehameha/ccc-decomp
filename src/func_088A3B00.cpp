/* 0x088A3B00 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x21C]; unsigned char v; };
extern "C" void func_088A3B00(S* s){ s->v = 1; }
