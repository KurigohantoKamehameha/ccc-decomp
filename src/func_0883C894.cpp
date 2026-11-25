/* 0x0883C894 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x40]; char v[4]; };
extern "C" void* func_0883C894(S* s){ return s->v; }
