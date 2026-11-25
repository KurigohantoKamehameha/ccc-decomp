/* 0x08959E00 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x50]; char v[4]; };
extern "C" void func_08873E34(void*);
extern "C" void func_08959E00(S* s){ func_08873E34(s->v); }
