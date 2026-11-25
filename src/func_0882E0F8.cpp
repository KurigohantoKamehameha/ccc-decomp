/* 0x0882E0F8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F2E30(void*);
extern "C" void func_0882E0F8(S* s){ func_088F2E30(s->v); }
