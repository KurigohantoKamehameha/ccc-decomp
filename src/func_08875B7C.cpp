/* 0x08875B7C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xB00]; unsigned char v; };
extern "C" void func_08875B7C(S* s){ s->v = 1; }
