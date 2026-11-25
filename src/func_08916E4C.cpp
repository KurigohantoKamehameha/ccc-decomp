/* 0x08916E4C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x4]; void* v; };
extern "C" void func_08918C38(void*);
extern "C" void func_08916E4C(S* s){ func_08918C38(s->v); }
