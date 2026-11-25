/* 0x08810A0C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x280]; unsigned int v; };
extern "C" void func_08810A0C(S* s){ s->v |= 0x1; }
