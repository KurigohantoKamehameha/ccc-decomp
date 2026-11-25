/* 0x08810DF4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x238]; unsigned int v; };
extern "C" void func_08810DF4(S* s){ s->v &= ~0x40; }
