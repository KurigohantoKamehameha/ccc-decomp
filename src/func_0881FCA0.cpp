/* 0x0881FCA0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x630]; char v[4]; };
extern "C" void func_08810E9C(void*);
extern "C" void func_0881FCA0(S* s){ func_08810E9C(s->v); }
