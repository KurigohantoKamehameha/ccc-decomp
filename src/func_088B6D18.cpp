/* 0x088B6D18 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { void* v; };
extern "C" void func_088E5E48(void*);
extern "C" void func_088B6D18(S* s){ func_088E5E48(s->v); }
