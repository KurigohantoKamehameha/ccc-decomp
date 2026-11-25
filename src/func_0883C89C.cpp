/* 0x0883C89C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xC0]; char v[4]; };
extern "C" void* func_0883C89C(S* s){ return s->v; }
