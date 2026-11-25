/* 0x0880B2B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x8D0]; char v[4]; };
extern "C" void func_0880F78C(void*);
extern "C" void func_0880B2B0(S* s){ func_0880F78C(s->v); }
