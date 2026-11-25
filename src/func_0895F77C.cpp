/* 0x0895F77C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { void* v; };
extern "C" void func_0896B124(void*);
extern "C" void func_0895F77C(S* s){ func_0896B124(s->v); }
