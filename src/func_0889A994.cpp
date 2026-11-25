/* 0x0889A994 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088B6B04(void*);
extern "C" void func_0889A994(S* s){ func_088B6B04(s->v); }
