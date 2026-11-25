/* 0x08959A84 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x50]; char v[4]; };
extern "C" void func_08874300(void*);
extern "C" void func_08959A84(S* s){ func_08874300(s->v); }
