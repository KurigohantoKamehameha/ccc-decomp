/* 0x0881FB88 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810D2C(void*);
extern "C" void func_0881FB88(S* s){ func_08810D2C(s->v); }
