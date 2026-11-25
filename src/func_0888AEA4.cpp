/* 0x0888AEA4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x120]; char v[4]; };
extern "C" void func_088B6C88(void*);
extern "C" void func_0888AEA4(S* s){ func_088B6C88(s->v); }
