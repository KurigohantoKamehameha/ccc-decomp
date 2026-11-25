/* 0x0889ABC8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A28D70;
extern "C" void func_0889ABC8(void){ if (D_08A28D70) { D_08A28D70->v = 1; D_08A28D70 = 0; } }
