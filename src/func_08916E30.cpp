/* 0x08916E30 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x4]; void* v; };
extern "C" void func_08918BE4(void*);
extern "C" void func_08916E30(S* s){ func_08918BE4(s->v); }
