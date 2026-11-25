/* 0x088D9098 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x1C0]; void* v; };
extern "C" void func_088D68A8(void*);
extern "C" void func_088D9098(S* s){ func_088D68A8(s->v); }
