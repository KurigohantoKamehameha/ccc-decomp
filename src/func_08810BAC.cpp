/* 0x08810BAC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x220]; int v; };
extern "C" void func_08810BAC(S* s, int x){ s->v = x; }
