/* 0x08810D38 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x23E]; unsigned char v; };
extern "C" void func_08810D38(S* s){ s->v = 0; }
