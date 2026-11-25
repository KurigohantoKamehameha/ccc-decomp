/* 0x0888E764 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xC8]; unsigned int v; };
extern "C" void func_0888E764(S* s){ s->v |= 0x8; }
