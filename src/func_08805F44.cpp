/* 0x08805F44 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x14B7]; char v[4]; };
extern "C" void func_088057A0(void*);
extern "C" void func_08805F44(S* s){ func_088057A0(s->v); }
