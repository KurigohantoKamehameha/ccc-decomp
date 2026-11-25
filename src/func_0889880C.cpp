/* 0x0889880C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x290]; char v[4]; };
extern "C" void func_088B6C88(void*);
extern "C" void func_0889880C(S* s){ func_088B6C88(s->v); }
