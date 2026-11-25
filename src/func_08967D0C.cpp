/* 0x08967D0C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x1F1]; unsigned char v; };
extern "C" void func_08967D0C(S* s){ s->v = 0; }
