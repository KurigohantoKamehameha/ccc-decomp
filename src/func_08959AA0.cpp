/* 0x08959AA0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x50]; char v[4]; };
extern "C" void func_08874714(void*);
extern "C" void func_08959AA0(S* s){ func_08874714(s->v); }
