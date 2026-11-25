/* 0x0889B4C0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x2B8]; unsigned char v; };
extern "C" void func_0889B4C0(S* s){ s->v = 1; }
