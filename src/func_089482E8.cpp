/* 0x089482E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { unsigned char v; };
extern "C" void func_089482E8(S* s){ s->v = 0; }
