/* 0x0889CF2C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x30]; unsigned int v; };
extern "C" void func_0889CF2C(S* s){ s->v |= 0x100; }
