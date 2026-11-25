/* 0x0882E300 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F35D8(void*);
extern "C" void func_0882E300(S* s){ func_088F35D8(s->v); }
