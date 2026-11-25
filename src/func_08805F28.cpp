/* 0x08805F28 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x14B7]; char v[4]; };
extern "C" void func_08805734(void*);
extern "C" void func_08805F28(S* s){ func_08805734(s->v); }
