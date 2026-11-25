/* 0x0881FC14 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810D78(void*);
extern "C" void func_0881FC14(S* s){ func_08810D78(s->v); }
